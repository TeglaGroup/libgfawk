%{
/*
libgfawk - A function-only AWK dialect (BASIC compiler)

Copyright (c) 2020 Tibor 'Igor2' Palinkas. All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:

  * 1. Redistributions of source code must retain the above copyright notice,
    this list of conditions and the following disclaimer.
  * 2. Redistributions in binary form must reproduce the above copyright
    notice, this list of conditions and the following disclaimer in the
    documentation and/or other materials provided with the distribution.
  * 3. Neither the name of the copyright holder nor the names of its
    contributors may be used to endorse or promote products derived from this
    software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

Project page: http://repo.hu/projects/libgfawk
Source code: svn://repo.hu/libgfawk/trunk
Contact the author: http://igor2.repo.hu/contact.html
*/

#define fbas_ctx_t gfawk_ctx_t

#include "config.h"
#include <stdlib.h>
#include <stdio.h>
#include <genht/hash.h>
#include "libgfawk.h"
#include "parser.h"
#include "fbas.y.tab.h"
#include "parser_fbas.h"
#include "symtab.h"
#include "compile.h"
#include "execute.h"

#define GFAWK_PUSH_IP() gfawk_push_num(ctx, ctx->code.used)
#define GFAWK_CURR_IP() ctx->code.used

#include "label_inlines.h"
#include "mainprog_inlines.h"

%}

%union {
	char *str;
	gfawk_num_t num;
}

%token BT_NEQ BT_GTEQ BT_LTEQ
%token BT_NIL
%token BT_IF BT_THEN BT_ELSE BT_FOR BT_TO BT_STEP BT_NEXT
%token BT_DO BT_WHILE BT_UNTIL BT_LOOP
%token BT_GOTO BT_DEF BT_END BT_LET BT_CURRFUNC

%token <str> BT_ID BT_STRING
%token <num> BT_NUM

%left BT_OR
%left BT_AND
%left BT_IN
%right '='
%left BT_NEQ BT_LTEQ '<' BT_GTEQ '>'
%left '@'
%left '+' '-'
%left '*' '/' BT_MOD
%left BT_NOT
%right '(' ')'
%%

script:
	{
		if (bas_init_labels(ctx) != 0) return -1;

		/* the first thing in a BASIC program is main() - emulate it */
		gfawk_symtab_regfunc(ctx, "main", GFAWK_CURR_IP(), 1, -1);
		
		ctx->fp = ctx->sp;
	}
	maybe_newlines
	program
	{
		bas_end_main(ctx);
		if (bas_uninit_labels(ctx) != 0) return -1;
	}
	;

program:
	  func_def newlines program
	| line program
	| BT_END newlines { bas_end_main(ctx); } program
	| /* empty */
	;

line:
	  lineno_label statement sep
	| statement sep
	;

sep:
	':' | newlines
	;

newlines:
	  '\n'
	| newlines '\n'
	;

maybe_newlines:
	newlines | /* empty */;

lineno_label:
	  BT_NUM      { bas_add_label(ctx, NULL, $1); }
	| BT_ID ':'   { bas_add_label(ctx, $1, 0); }
	;

statement:
	  s_goto
	| e_call      { gfawkc_addi(ctx, GFAWKI_POP); /* void experssion's result value shall be removed from the stack */ }
	| s_assign
	| s_if
	| s_for
	| s_loops
	| s_return
	;

s_goto:
	  BT_GOTO BT_ID  { bas_add_jump(ctx, $2, 0); }
	| BT_GOTO BT_NUM { bas_add_jump(ctx, NULL, $2); }
	;

s_assign:
	  BT_LET assign
	|        assign
;

assign:
	var '=' expr { gfawkc_addi(ctx, GFAWKI_SET); gfawkc_addi(ctx, GFAWKI_PUSH_SYMVAL); gfawkc_addi(ctx, GFAWKI_POP); /* void expr*/ }
	;

/* The top of the stack between two statements is the function return value; pop it and allow expr to replace it */
s_return:
	  BT_LET BT_CURRFUNC '=' { gfawkc_addi(ctx, GFAWKI_POP); } expr
	|        BT_CURRFUNC '=' { gfawkc_addi(ctx, GFAWKI_POP); } expr
	;

s_if:
		if_then statement
			{
				size_t jmp1 = gfawk_pop_num(ctx, 1);
				ctx->code.code[jmp1].data.num = GFAWK_CURR_IP();
			}

		| if_then
		newlines func_body
			{
				size_t jmp1 = gfawk_pop_num(ctx, 1);
				ctx->code.code[jmp1].data.num = GFAWK_CURR_IP();
			}
		BT_END BT_IF
		| if_then
		newlines func_body
		BT_ELSE
		{
			gfawkc_addi(ctx, GFAWKI_JMP);
			GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 777);
		}
		newlines func_body
		{
			size_t jmp_then_post = gfawk_pop_num(ctx, 1), jmp_if = gfawk_pop_num(ctx, 1);
			ctx->code.code[jmp_then_post].data.num = GFAWK_CURR_IP();
			ctx->code.code[jmp_if].data.num = jmp_then_post+1;
		}
		BT_END BT_IF
	;

if_then:
	BT_IF expr BT_THEN    { gfawkc_addi(ctx, GFAWKI_POPJZ); GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 777); }
	;

s_for:
	s_for_in
	| s_for_plain
	;

s_for_in:
	BT_FOR var BT_IN var newlines
			{
				gfawkc_addi(ctx, GFAWKI_FORIN_FIRST);
				gfawkc_addi(ctx, GFAWKI_JMP); /* skip statements first, so next can load the variable first */
				gfawkc_addnum(ctx, 0);
				GFAWK_PUSH_IP();
			}
		func_body
			{
				size_t begin = gfawk_pop_num(ctx, 1);
				gfawkc_addi(ctx, GFAWKI_FORIN_NEXT);
				gfawkc_addnum(ctx, begin);
				ctx->code.code[begin-1].data.num = GFAWK_CURR_IP()-2;
			}
		for_next
	;

s_for_plain:
	BT_FOR BT_ID '='
			{
				gfawkc_addi(ctx, GFAWKI_MAKE_SYMREF);
				gfawkc_addsymref(ctx, $2, 0, ctx->compiler.funcdef_offs);
				gfawkc_addnum(ctx, 0);
			}
			expr
			{
				gfawkc_addi(ctx, GFAWKI_SET);
				gfawkc_addi(ctx, GFAWKI_PUSH_SYMVAL);
				gfawkc_addi(ctx, GFAWKI_POP); /* void expr */

				gfawkc_addi(ctx, GFAWKI_JMP); /* jump-in: in the first iteration, skip condition and step and start at the body  */
				GFAWK_PUSH_IP(); /* slot A */
				gfawkc_addnum(ctx, 0);

				GFAWK_PUSH_IP(); /* slot B */
			}
			BT_TO expr
			{
				/* check range : if ((to-VAR)*step) >= 0, we can continue  - it's really  ((to-(VAR-step))*step) >= 0 because we step only after deciding */

				/* 'to' expr is already on the stack get the VAR and sub from 'to' */
				gfawkc_addi(ctx, GFAWKI_MAKE_SYMREF);
				gfawkc_addsymref(ctx, $2, 0, ctx->compiler.funcdef_offs);
				gfawkc_addnum(ctx, 0);
				gfawkc_addi(ctx, GFAWKI_PUSH_SYMVAL);
				gfawkc_addi(ctx, GFAWKI_SUB);
			}
			for_step    /* 3rd expr - shall be run at the end */
			{
				/* need to dup the top 2 cells for the mul so step can be preserved for the actual stepping, plus swap them for adjusting VAR with step */
				gfawkc_addi(ctx, GFAWKI_PUSH_REL); gfawkc_addnum(ctx, -1);
				gfawkc_addi(ctx, GFAWKI_PUSH_REL); gfawkc_addnum(ctx, -3);

				/* step and (to-VAR) are on the stack */
				gfawkc_addi(ctx, GFAWKI_PUSH_REL); gfawkc_addnum(ctx, -2);
				gfawkc_addi(ctx, GFAWKI_SUB);

				/* step and (to-(VAR-step)) are on the stack */
				gfawkc_addi(ctx, GFAWKI_MUL);

				/* push 0; stack is ((to-(VAR-step))*step),0 now */
				gfawkc_addi(ctx, GFAWKI_PUSH_NUM); gfawkc_addnum(ctx, 0);

				gfawkc_addi(ctx, GFAWKI_GTEQ);
				gfawkc_addi(ctx, GFAWKI_POPJZ); /* jump out on false */
				GFAWK_PUSH_IP(); /* slot C */

				gfawkc_addnum(ctx, 0);

				/* step; stack is [1-] = step, [-2] = ((to-(VAR-step))*step) */

				gfawkc_addi(ctx, GFAWKI_MAKE_SYMREF);
				gfawkc_addsymref(ctx, $2, 0, ctx->compiler.funcdef_offs);
				gfawkc_addnum(ctx, 0);
				gfawkc_addi(ctx, GFAWKI_PUSH_TOPVAR);
				gfawkc_addi(ctx, GFAWKI_PUSH_REL); gfawkc_addnum(ctx, -3);  /* [-1]=VAR, [-2]=step, [-3]=... */
				gfawkc_addi(ctx, GFAWKI_ADD); gfawkc_addi(ctx, GFAWKI_SET);

				gfawkc_addi(ctx, GFAWKI_POP); /* void expr (stepping) */
				gfawkc_addi(ctx, GFAWKI_POP); /* remove step */
				gfawkc_addi(ctx, GFAWKI_POP); /* remove the original ((to-VAR)*step)*/

				gfawkc_addi(ctx, GFAWKI_JMP); /* skip 3rd expr */
				GFAWK_PUSH_IP(); /* slot D */
				gfawkc_addnum(ctx, 0);


				gfawkc_addi(ctx, GFAWKI_JMP); /* jump back to the check */
				GFAWK_PUSH_IP(); /* slot E */
				gfawkc_addnum(ctx, 0);
			}
			newlines func_body for_next
			{
				size_t jumpin, jback3rd, jskip, jout, rerun;

				jback3rd = gfawk_pop_num(ctx, 1); /* slot E */
				jskip = gfawk_pop_num(ctx, 1);    /* slot D */
				jout = gfawk_pop_num(ctx, 1);     /* slot C */
				rerun = gfawk_pop_num(ctx, 1);    /* slot B */
				jumpin = gfawk_pop_num(ctx, 1);   /* slot A */

				gfawkc_addi(ctx, GFAWKI_JMP); /* jump back to execute the 3rd expr */
				gfawkc_addnum(ctx, jskip+1);

				ctx->code.code[jumpin].data.num = jback3rd+1;
				ctx->code.code[jback3rd].data.num = rerun;
				ctx->code.code[jskip].data.num = jback3rd+1;
				ctx->code.code[jout].data.num = GFAWK_CURR_IP();
				gfawkc_addi(ctx, GFAWKI_POP);
				gfawkc_addi(ctx, GFAWKI_POP);
			}
	;

for_step:
	  /* empty */ { gfawkc_addi(ctx, GFAWKI_PUSH_NUM); gfawkc_addnum(ctx, 1); }
	| BT_STEP expr
	;

for_next:
	  BT_NEXT
	| BT_NEXT var     { gfawkc_addi(ctx, GFAWKI_POP); /* void experssion */ }
	;

s_loops:
	BT_DO { GFAWK_PUSH_IP(); /*jump back here to repeat */ } s_loop_body;

s_loop_body:
	  s_while_loop
	| s_until_loop
	| s_loop_while
	| s_loop_until
	;

s_while_loop:
	BT_WHILE expr newlines           { gfawkc_addi(ctx, GFAWKI_POPJZ); GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 0); }
		func_body
		BT_LOOP                        { loop_pretest_jumpback(); }
		;

s_until_loop:
	BT_UNTIL expr newlines           { gfawkc_addi(ctx, GFAWKI_POPJNZ); GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 0); }
		func_body
		BT_LOOP                        { loop_pretest_jumpback(); }
		;

s_loop_while:
	newlines func_body
		BT_LOOP BT_WHILE expr          { gfawkc_addi(ctx, GFAWKI_POPJNZ); gfawkc_addnum(ctx, gfawk_pop_num(ctx, 1));}
		;

s_loop_until:
	newlines func_body
		BT_LOOP BT_UNTIL expr          { gfawkc_addi(ctx, GFAWKI_POPJZ); gfawkc_addnum(ctx, gfawk_pop_num(ctx, 1));}
		;


expr:
	  BT_NUM                      { gfawkc_addi(ctx, GFAWKI_PUSH_NUM); gfawkc_addnum(ctx, $1); }
	| BT_STRING                   { gfawkc_addi(ctx, GFAWKI_PUSH_STR); gfawkc_adds(ctx, $1); gfawk_free(ctx, $1); }
	| BT_NIL                      { gfawkc_addi(ctx, GFAWKI_PUSH_NIL); }
	| var                         { gfawkc_addi(ctx, GFAWKI_PUSH_SYMVAL); }
	| '&' var                     /* done in var */
	| e_call
	| '(' expr ')'                /* done implicitly by the parser */
	| expr '=' expr               { gfawkc_addi(ctx, GFAWKI_EQ); }
	| expr BT_NEQ expr            { gfawkc_addi(ctx, GFAWKI_NEQ); }
	| expr BT_GTEQ expr           { gfawkc_addi(ctx, GFAWKI_GTEQ); }
	| expr BT_LTEQ expr           { gfawkc_addi(ctx, GFAWKI_LTEQ); }
	| expr '>' expr               { gfawkc_addi(ctx, GFAWKI_GT); }
	| expr '<' expr               { gfawkc_addi(ctx, GFAWKI_LT); }
	| expr BT_IN var              { gfawkc_addi(ctx, GFAWKI_IN); }
	| e_or
	| e_and
	| expr '+' expr               { gfawkc_addi(ctx, GFAWKI_ADD); }
	| expr '-' expr               { gfawkc_addi(ctx, GFAWKI_SUB); }
	| expr '*' expr               { gfawkc_addi(ctx, GFAWKI_MUL); }
	| expr '/' expr               { gfawkc_addi(ctx, GFAWKI_DIV); }
	| expr BT_MOD expr            { gfawkc_addi(ctx, GFAWKI_MOD); }
	| '-' expr                    { gfawkc_addi(ctx, GFAWKI_NEG); }
	| '+' expr                    /* a positive number is the same number, don't do anything */
	| BT_NOT expr                 { gfawkc_addi(ctx, GFAWKI_NOT); }
	| expr '@' expr               { gfawkc_addi(ctx, GFAWKI_CONCAT); }
	;

var:
	BT_ID          { gfawk_push_num(ctx, ctx->compiler.numidx); ctx->compiler.numidx = 0; }
		arridx
		{
			gfawkc_addi(ctx, GFAWKI_MAKE_SYMREF);
			gfawkc_addsymref(ctx, $1, ctx->compiler.numidx, ctx->compiler.funcdef_offs);
			gfawkc_addnum(ctx, ctx->compiler.numidx);
			gfawk_free(ctx, $1);
			ctx->compiler.numidx = gfawk_pop_num(ctx, 1);
		}
	;

arridx:
	  /* empty */
	| arridx '[' ']'           { ctx->compiler.numidx = -1; }
	| arridx '[' aix_expr ']'  { ctx->compiler.numidx++; }
	| arridx '.' BT_ID         { ctx->compiler.numidx++; gfawkc_addi(ctx, GFAWKI_PUSH_STR); gfawkc_adds(ctx, $3); gfawk_free(ctx, $3); }
	| arridx '.' BT_STRING     { ctx->compiler.numidx++; gfawkc_addi(ctx, GFAWKI_PUSH_STR); gfawkc_adds(ctx, $3); gfawk_free(ctx, $3); }
	;

aix_expr: /* array index expression */
	  expr
	| aix_expr ','  { parse_aix_expr(); }
		expr          { gfawkc_addi(ctx, GFAWKI_CONCAT); }
	;

/* lazy OR evaluation */
e_or:
	expr BT_OR             { lazy_binop1(ctx, 1); }
		expr                 { lazy_binop2(ctx, 1); }
	;

/* lazy AND evaluation */
e_and:
	expr BT_AND             { lazy_binop1(ctx, 0); }
		expr                  { lazy_binop2(ctx, 0); }
	;

e_call:
	var '('                      { gfawk_push_num(ctx, ctx->compiler.numargs); ctx->compiler.numargs = 0; }
		call_arg ')'
		{
			size_t old_numargs;

			old_numargs = gfawk_pop_num(ctx, 1);

			gfawkc_addi(ctx, GFAWKI_CALL);
			gfawkc_addnum(ctx, ctx->compiler.numargs);
			ctx->compiler.numargs = old_numargs;
		}
	;

call_arg:
	  /* empty */
	| expr                 { ctx->compiler.numargs++; }
	| expr ',' call_arg    { ctx->compiler.numargs++; }
	;

func_def:
	{
		gfawk_cell_t *lc = gfawk_push_alloc(ctx), *lc2 = gfawk_push_alloc(ctx);
		lc->data.arr = (gfawk_arr_t *)ctx->compiler.labels;
		lc2->data.arr = (gfawk_arr_t *)ctx->compiler.lablink;
		if (bas_init_labels(ctx) != 0) return -1;
		gfawk_push_num(ctx, ctx->fp);  /* we are really in main, that has an fp and numargs; save and reset it */
		gfawkc_addi(ctx, GFAWKI_JMP); GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 777); /* we are really in main() - need to jump over the function */
		ctx->fp = ctx->sp;
		ctx->compiler.funcdef_offs = ctx->sp;
	}
	BT_DEF BT_ID                         { ctx->compiler.numfixedargs = -1; ctx->compiler.numargs = 0; }
		'(' arg_def ')'                    { gfawk_symtab_regfunc(ctx, $3, GFAWK_CURR_IP(), ctx->compiler.numargs, ctx->compiler.numfixedargs); ctx->fp = ctx->sp; ctx->parser.curr_func = $3; gfawkc_addi(ctx, GFAWKI_PUSH_NIL); /* this is going to be the return value */ }
		newlines
	func_body
	BT_END BT_DEF
	{
		int res;
		size_t jmp_over, n;
		gfawk_cell_t cell;

		/* epilogue */
		gfawkc_addi(ctx, GFAWKI_RET);
		gfawkc_addnum(ctx, ctx->compiler.numargs + (ctx->compiler.numfixedargs >= 0));
		for(n = 0; n < ctx->compiler.numargs + (ctx->compiler.numfixedargs >= 0); n++) {
			gfawk_cell_t cell;
			gfawk_pop(ctx, &cell);
			gfawk_cell_free(ctx, &cell);
		}

		ctx->fp = 0;
		jmp_over = gfawk_pop_num(ctx, 1); /* go back to set the jump-over address */
		ctx->code.code[jmp_over].data.num = GFAWK_CURR_IP();
		ctx->fp = gfawk_pop_num(ctx, 1);
		ctx->compiler.funcdef_offs = 0;

		res = bas_uninit_labels(ctx);
		gfawk_pop(ctx, &cell); ctx->compiler.lablink = (htpp_t *)cell.data.arr;
		gfawk_pop(ctx, &cell); ctx->compiler.labels = (htpp_t *)cell.data.arr;
		free(ctx->parser.curr_func); ctx->parser.curr_func = NULL;
		if (res != 0) return -1;
	}
	;

arg_def:
	  /* empty */
	| BT_ID                                      { gfawk_push_str(ctx, $1); gfawk_free(ctx, $1); ctx->compiler.numargs++; }
	| '.' '.' '.'                                { ctx->compiler.numfixedargs = ctx->compiler.numargs; gfawk_push_str(ctx, "VARARG"); }
	| arg_def ',' BT_ID                          { gfawk_push_str(ctx, $3); gfawk_free(ctx, $3); ctx->compiler.numargs++; }
	| arg_def ',' '.' '.' '.'                    { ctx->compiler.numfixedargs = ctx->compiler.numargs; gfawk_push_str(ctx, "VARARG"); }
	;

func_body:
	  line func_body
	| /* empty */
	;

%%

GFAWK_API void fbas_error(gfawk_ctx_t *ctx, fbas_STYPE tok, const char *msg) { libgfawk_error(ctx, msg, ctx->parser.isp->fn, ctx->parser.isp->line+1, ctx->parser.isp->col+1); }

GFAWK_API int gfawk_lex_fbas(fbas_STYPE *lval, gfawk_ctx_t *ctx);
GFAWK_API int gfawk_parse_fbas(gfawk_ctx_t *ctx) { gfawk_parser_loop(fbas_yyctx_t, fbas_STYPE, gfawk_lex_fbas, fbas_parse, ctx, fbas_RES_NEXT, fbas_RES_DONE); }
