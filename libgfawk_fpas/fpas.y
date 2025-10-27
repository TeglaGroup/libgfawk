%{
/*
libgfawk - A function-only AWK dialect (pascal compiler)

Copyright (c) 2019..2020 Tibor 'Igor2' Palinkas. All rights reserved.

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

#define fpas_ctx_t gfawk_ctx_t

#include "config.h"
#include <stdlib.h>
#include <stdio.h>
#include <genht/hash.h>
#include "libgfawk.h"
#include "parser.h"
#include "fpas.y.tab.h"
#include "parser_fpas.h"
#include "symtab.h"
#include "compile.h"
#include "execute.h"

#define GFAWK_PUSH_IP() gfawk_push_num(ctx, ctx->code.used)
#define GFAWK_CURR_IP() ctx->code.used

#define pas_func_ret() \
	gfawkc_addi(ctx, GFAWKI_RET); \
	gfawkc_addnum(ctx, ctx->compiler.numargs + (ctx->compiler.numfixedargs >= 0));

%}

%parse-param {gfawk_ctx_t *ctx}
%lex-param {gfawk_ctx_t *ctx}

%union {
	char *str;
	gfawk_num_t num;
}

%token PT_NEQ PT_GTEQ PT_LTEQ
%token PT_NIL
%token PT_IF PT_THEN PT_ELSE
%token PT_DO PT_WHILE PT_REPEAT PT_UNTIL PT_FOR PT_DOWN PT_TO
%token PT_FUNCTION PT_BEGIN PT_END PT_CURRFUNC  PT_EXIT

%token <str> PT_ID PT_STRING
%token <num> PT_NUM

%type <num> for_to

%left PT_OR
%left PT_AND
%left PT_IN
%left '=' PT_NEQ PT_LTEQ '<' PT_GTEQ '>'
%left '@'
%left '+' '-'
%left '*' '/' '%'
%left PT_NOT
%right '(' ')'

%%

script:
	{ gfawkc_addi(ctx, GFAWKI_ABORT); gfawkc_addcs(ctx, "uninitialized execute"); }
	program
	{ gfawkc_addi(ctx, GFAWKI_ABORT); gfawkc_addcs(ctx, "ran beyond the script"); }
	;

program:
	func_def program
	| /* empty */
	;

/* statements to be used in normal context (statement in 'if' needs special casing) */
statement_noif:
	  s_assign
	| e_call          { gfawkc_addi(ctx, GFAWKI_POP); /* void experssion's result value shall be removed from the stack */ }
	| s_ret_assign
	| s_exit
	| s_loops
	| s_for
	| PT_BEGIN statements PT_END
	;

statement_in_if:
	  statement_noif
	| s_if
	;

statements:
	  /* empty */
	| statements statement
	;

/* A single statement, always terminated with ';' */
statement:
	  statement_noif ';'
	| s_if
	;

s_assign:
	var ':' '=' expr  { gfawkc_addi(ctx, GFAWKI_SET); gfawkc_addi(ctx, GFAWKI_PUSH_SYMVAL); gfawkc_addi(ctx, GFAWKI_POP); }
	;

/* The top of the stack between two statements is the function return value; pop it and allow expr to replace it */
s_ret_assign:
	PT_CURRFUNC ':' '=' { gfawkc_addi(ctx, GFAWKI_POP); }   expr
	;

s_exit:
	  PT_EXIT  { pas_func_ret(); }
	| PT_EXIT '('   { gfawkc_addi(ctx, GFAWKI_POP); }   expr ')'  { pas_func_ret(); }
	;


s_for:
	  s_for_plain
	| s_for_in
	;

s_for_in:
	PT_FOR var PT_IN var PT_DO
			{
				gfawkc_addi(ctx, GFAWKI_FORIN_FIRST);
				gfawkc_addi(ctx, GFAWKI_JMP); /* skip statements first, so next can load the variable first */
				gfawkc_addnum(ctx, 0);
				GFAWK_PUSH_IP();
			}
		statement_in_if
			{
				size_t begin = gfawk_pop_num(ctx, 1);
				gfawkc_addi(ctx, GFAWKI_FORIN_NEXT);
				gfawkc_addnum(ctx, begin);
				ctx->code.code[begin-1].data.num = GFAWK_CURR_IP()-2;
			}
	;

s_for_plain:
	PT_FOR PT_ID ':' '='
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
			for_to      /* hidden 3rd expr: stepping by +1 or -1 - shall be run at the end */
			{
		/* check range : if ((to-VAR)*step) >= 0, we can continue  - it's really  ((to-(VAR-step))*step) >= 0 because we step only after deciding */

				/* 'to' expr is already on the stack get the VAR and sub from 'to' */
				gfawkc_addi(ctx, GFAWKI_MAKE_SYMREF);
				gfawkc_addsymref(ctx, $2, 0, ctx->compiler.funcdef_offs);
				gfawkc_addnum(ctx, 0);
				gfawkc_addi(ctx, GFAWKI_PUSH_SYMVAL);
				gfawkc_addi(ctx, GFAWKI_SUB);


				/* stepping is returned by 'for_to' */
				gfawkc_addi(ctx, GFAWKI_PUSH_NUM); gfawkc_addnum(ctx, $8);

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
			PT_DO statement_in_if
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

/* push stepping at the end */
for_to:
	  PT_TO expr { $$ = +1; }
	| PT_DOWN PT_TO expr { $$ = -1; }
	;

s_loops:
	  s_while_do
	| s_repeat_until
	;

s_while_do:
	PT_WHILE                         { GFAWK_PUSH_IP(); }
		expr PT_DO                     { gfawkc_addi(ctx, GFAWKI_POPJZ); GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 0); }
		statement_in_if                { loop_pretest_jumpback(); }
	;

s_repeat_until:
	PT_REPEAT                        { GFAWK_PUSH_IP(); /*jump back here to repeat */ }
		statements
		PT_UNTIL expr                  { gfawkc_addi(ctx, GFAWKI_POPJZ); gfawkc_addnum(ctx, gfawk_pop_num(ctx, 1));}
		;

s_if:
		if_then statement_in_if ';'
			{
				size_t jmp1 = gfawk_pop_num(ctx, 1);
				ctx->code.code[jmp1].data.num = GFAWK_CURR_IP();
			}
		| if_then statement_in_if PT_ELSE
		{
			gfawkc_addi(ctx, GFAWKI_JMP);
			GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 777);
		}
		statement
		{
			size_t jmp_then_post = gfawk_pop_num(ctx, 1), jmp_if = gfawk_pop_num(ctx, 1);
			ctx->code.code[jmp_then_post].data.num = GFAWK_CURR_IP();
			ctx->code.code[jmp_if].data.num = jmp_then_post+1;
		}
	;

if_then:
	PT_IF expr PT_THEN    { gfawkc_addi(ctx, GFAWKI_POPJZ); GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 777); }
	;

func_def:
	PT_FUNCTION PT_ID                  { ctx->compiler.numfixedargs = -1; ctx->compiler.numargs = 0; }
		'(' arg_def ')' ';'              { gfawk_symtab_regfunc(ctx, $2, GFAWK_CURR_IP(), ctx->compiler.numargs, ctx->compiler.numfixedargs); ctx->fp = ctx->sp; ctx->parser.curr_func = $2; gfawkc_addi(ctx, GFAWKI_PUSH_NIL); /* this is going to be the return value */ }
		PT_BEGIN statements PT_END ';'
		{
			int n;
			pas_func_ret();
			for(n = 0; n < ctx->compiler.numargs + (ctx->compiler.numfixedargs >= 0); n++) {
				gfawk_cell_t cell;
				gfawk_pop(ctx, &cell);
				gfawk_cell_free(ctx, &cell);
			}
			ctx->fp = 0;
			free(ctx->parser.curr_func); ctx->parser.curr_func = NULL;
		}
	;

arg_def:
	  /* empty */
	| PT_ID                                      { gfawk_push_str(ctx, $1); gfawk_free(ctx, $1); ctx->compiler.numargs++; }
	| '.' '.' '.'                                { ctx->compiler.numfixedargs = ctx->compiler.numargs; gfawk_push_str(ctx, "VARARG"); }
	| arg_def ';' PT_ID                          { gfawk_push_str(ctx, $3); gfawk_free(ctx, $3); ctx->compiler.numargs++; }
	| arg_def ';' '.' '.' '.'                    { ctx->compiler.numfixedargs = ctx->compiler.numargs; gfawk_push_str(ctx, "VARARG"); }
	;


expr:
	  PT_NUM                       { gfawkc_addi(ctx, GFAWKI_PUSH_NUM); gfawkc_addnum(ctx, $1); }
	| PT_STRING                    { gfawkc_addi(ctx, GFAWKI_PUSH_STR); gfawkc_adds(ctx, $1); gfawk_free(ctx, $1); }
	| PT_NIL                       { gfawkc_addi(ctx, GFAWKI_PUSH_NIL); }
	| var                          { gfawkc_addi(ctx, GFAWKI_PUSH_SYMVAL); }
	| '&' var                      /* done in var */
	| e_call
	| '(' expr ')'                /* done implicitly by the parser */
	| expr '=' expr               { gfawkc_addi(ctx, GFAWKI_EQ); }
	| expr PT_NEQ expr            { gfawkc_addi(ctx, GFAWKI_NEQ); }
	| expr PT_GTEQ expr           { gfawkc_addi(ctx, GFAWKI_GTEQ); }
	| expr PT_LTEQ expr           { gfawkc_addi(ctx, GFAWKI_LTEQ); }
	| expr '>' expr               { gfawkc_addi(ctx, GFAWKI_GT); }
	| expr '<' expr               { gfawkc_addi(ctx, GFAWKI_LT); }
	| expr PT_IN var              { gfawkc_addi(ctx, GFAWKI_IN); }
	| e_or
	| e_and
	| expr '+' expr               { gfawkc_addi(ctx, GFAWKI_ADD); }
	| expr '-' expr               { gfawkc_addi(ctx, GFAWKI_SUB); }
	| expr '*' expr               { gfawkc_addi(ctx, GFAWKI_MUL); }
	| expr '/' expr               { gfawkc_addi(ctx, GFAWKI_DIV); }
	| expr '%' expr               { gfawkc_addi(ctx, GFAWKI_MOD); }
	| '-' expr                    { gfawkc_addi(ctx, GFAWKI_NEG); }
	| '+' expr                    /* a positive number is the same number, don't do anything */
	| PT_NOT expr                 { gfawkc_addi(ctx, GFAWKI_NOT); }
	| expr '@' expr               { gfawkc_addi(ctx, GFAWKI_CONCAT); }
	;

var:
	PT_ID          { gfawk_push_num(ctx, ctx->compiler.numidx); ctx->compiler.numidx = 0; }
		arridx
		{
			gfawkc_addi(ctx, GFAWKI_MAKE_SYMREF);
			gfawkc_addsymref(ctx, $1, ctx->compiler.numidx, 0);
			gfawkc_addnum(ctx, ctx->compiler.numidx);
			gfawk_free(ctx, $1);
			ctx->compiler.numidx = gfawk_pop_num(ctx, 1);
		}
	;

arridx:
	  /* empty */
	| arridx '[' ']'           { ctx->compiler.numidx = -1; }
	| arridx '[' aix_expr ']'  { ctx->compiler.numidx++; }
	| arridx '.' PT_ID         { ctx->compiler.numidx++; gfawkc_addi(ctx, GFAWKI_PUSH_STR); gfawkc_adds(ctx, $3); gfawk_free(ctx, $3); }
	| arridx '.' PT_STRING     { ctx->compiler.numidx++; gfawkc_addi(ctx, GFAWKI_PUSH_STR); gfawkc_adds(ctx, $3); gfawk_free(ctx, $3); }
	;

aix_expr: /* array index expression */
	  expr
	| aix_expr ','   { parse_aix_expr(); }
		expr           { gfawkc_addi(ctx, GFAWKI_CONCAT); }
	;

/* lazy OR evaluation */
e_or:
	expr PT_OR             { lazy_binop1(ctx, 1); }
		expr                 { lazy_binop2(ctx, 1); }
	;

/* lazy AND evaluation */
e_and:
	expr PT_AND             { lazy_binop1(ctx, 0); }
		expr                  { lazy_binop2(ctx, 0); }
	;

e_call:
	expr '('                      { gfawk_push_num(ctx, ctx->compiler.numargs); ctx->compiler.numargs = 0; ctx->code.used--; /* remove push_symval on the func symref */ }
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

%%

GFAWK_API void fpas_error(fpas_ctx_t *ctx, fpas_STYPE tok, const char *msg) { libgfawk_error(ctx, msg, ctx->parser.isp->fn, ctx->parser.isp->line+1, ctx->parser.isp->col+1); }

GFAWK_API int gfawk_lex_fpas(fpas_STYPE *lval, gfawk_ctx_t *ctx);
GFAWK_API int gfawk_parse_fpas(gfawk_ctx_t *ctx) { gfawk_parser_loop(fpas_yyctx_t, fpas_STYPE, gfawk_lex_fpas, fpas_parse, ctx, fpas_RES_NEXT, fpas_RES_DONE); }
