%{
/*
libgfawk - A function-only AWK dialect

Copyright (c) 2017..2020 Tibor 'Igor2' Palinkas. All rights reserved.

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

#include <libgfawk/config.h>
#include <stdlib.h>
#include <libgfawk/libgfawk.h>
#include <libgfawk/parser.h>
#include "gfawk.y.tab.h"
#include "parser_gfawk.h"
#include <libgfawk/symtab.h>
#include <libgfawk/compile.h>
#include <libgfawk/execute.h>
%}

%union {
	char *str;
	gfawk_num_t num;
}

%token T_FUNCTION T_EQ T_NEQ T_GTEQ T_LTEQ
%token T_PLEQ T_MIEQ T_MUEQ T_DIEQ T_MOEQ T_NIL
%token T_IF T_ELSE T_FOR T_IN T_DO T_WHILE T_RETURN

%token <str> T_ID T_STRING
%token <num> T_NUM

%right '=' T_PLEQ T_MIEQ T_MUEQ T_DIEQ T_MOEQ
%right '?' ':'
%left T_OR
%left T_AND
%left T_IN
%left T_EQ T_NEQ  T_LTEQ '<' T_GTEQ '>'
%left '@'
%left '+' '-'
%left '*' '/' '%'
%left '!'
%left T_MM T_PP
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

func_def:
	T_FUNCTION T_ID                              { ctx->compiler.numfixedargs = -1; ctx->compiler.numargs = 0; }
		'(' arg_def ')'                            { gfawk_symtab_regfunc(ctx, $2, GFAWK_CURR_IP(), ctx->compiler.numargs, ctx->compiler.numfixedargs); gfawk_free(ctx, $2); ctx->fp = ctx->sp; }
		'{' statements '}'
		{
			int n;
			gfawkc_addi(ctx, GFAWKI_PUSH_NIL);
			gfawkc_addi(ctx, GFAWKI_RET);
			gfawkc_addnum(ctx, ctx->compiler.numargs + (ctx->compiler.numfixedargs >= 0));
			for(n = 0; n < ctx->compiler.numargs + (ctx->compiler.numfixedargs >= 0); n++) {
				gfawk_cell_t cell;
				gfawk_pop(ctx, &cell);
				gfawk_cell_free(ctx, &cell);
			}
			ctx->fp = 0;
		}
	;

arg_def:
	  /* empty */
	| T_ID                                       { gfawk_push_str(ctx, $1); gfawk_free(ctx, $1); ctx->compiler.numargs++; }
	| '.' '.' '.'                                { ctx->compiler.numfixedargs = ctx->compiler.numargs; gfawk_push_str(ctx, "VARARG"); }
	| arg_def ',' T_ID                           { gfawk_push_str(ctx, $3); gfawk_free(ctx, $3); ctx->compiler.numargs++; }
	| arg_def ',' '.' '.' '.'                    { ctx->compiler.numfixedargs = ctx->compiler.numargs; gfawk_push_str(ctx, "VARARG"); }
	;

statement:
	  expr ';'           { gfawkc_addi(ctx, GFAWKI_POP); /* void experssion's result value shall be removed from the stack */ }
	| s_if
	| s_for
	| s_while
	| s_do
	| T_RETURN expr ';'  { gfawkc_addi(ctx, GFAWKI_RET); gfawkc_addnum(ctx, ctx->compiler.numargs+ (ctx->compiler.numfixedargs >= 0)); }
	| T_RETURN ';'       { gfawkc_addi(ctx, GFAWKI_PUSH_NIL); gfawkc_addi(ctx, GFAWKI_RET); gfawkc_addnum(ctx, ctx->compiler.numargs+ (ctx->compiler.numfixedargs >= 0)); }
	| '{' statements '}'
	| ';'
	;

statements:
	  /* empty */
	| statements statement
	;

s_if:
		if_then
			{
				size_t jmp1 = gfawk_pop_num(ctx, 1);
				ctx->code.code[jmp1].data.num = GFAWK_CURR_IP();
			}
		| if_then T_ELSE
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
	T_IF '(' expr ')'    { gfawkc_addi(ctx, GFAWKI_POPJZ); GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 777); }
		statement
	;

s_for:
	  s_for_plain
	| s_for_in
	;

s_for_in:
	T_FOR '(' var T_IN var ')'
			{
				gfawkc_addi(ctx, GFAWKI_FORIN_FIRST);
				gfawkc_addi(ctx, GFAWKI_JMP); /* skip statements first, so next can load the variable first */
				gfawkc_addnum(ctx, 0);
				GFAWK_PUSH_IP();
			}
		statement
			{
				size_t begin = gfawk_pop_num(ctx, 1);
				gfawkc_addi(ctx, GFAWKI_FORIN_NEXT);
				gfawkc_addnum(ctx, begin);
				ctx->code.code[begin-1].data.num = GFAWK_CURR_IP()-2;
			}
	;


s_for_plain:
	T_FOR '(' maybe_expr ';'
			{
				gfawkc_addi(ctx, GFAWKI_POP); /* void expr */
				GFAWK_PUSH_IP(); /* slot A */
			}
		maybe_expr ';'
			{
				gfawkc_addi(ctx, GFAWKI_POPJZ); /* jump out on false */
				GFAWK_PUSH_IP(); /* slot B */
				gfawkc_addnum(ctx, 0);
				gfawkc_addi(ctx, GFAWKI_JMP); /* skip 3rd expr */
				GFAWK_PUSH_IP(); /* slot C */
				gfawkc_addnum(ctx, 0);
			}
		maybe_expr ')'    /* 3rd expr - shall be run at the end */
			{
				gfawkc_addi(ctx, GFAWKI_POP); /* void expr */
				gfawkc_addi(ctx, GFAWKI_JMP); /* jump back to the check */
				GFAWK_PUSH_IP(); /* slot D */
				gfawkc_addnum(ctx, 0);
			}
		statement
			{
				size_t jback3rd, jskip, jout, rerun;

				jback3rd = gfawk_pop_num(ctx, 1); /* slot D */
				jskip = gfawk_pop_num(ctx, 1);    /* slot C */
				jout = gfawk_pop_num(ctx, 1);     /* slot B */
				rerun = gfawk_pop_num(ctx, 1);    /* slot A */

				gfawkc_addi(ctx, GFAWKI_JMP); /* jump back to execute the 3rd expr */
				gfawkc_addnum(ctx, jskip+1);

				ctx->code.code[jback3rd].data.num = rerun;
				ctx->code.code[jskip].data.num = jback3rd+1;
				ctx->code.code[jout].data.num = GFAWK_CURR_IP();
			}
	;


s_do:
	T_DO                                            { GFAWK_PUSH_IP(); }
		statement T_WHILE '(' expr ')'                { gfawkc_addi(ctx, GFAWKI_POPJNZ); gfawkc_addnum(ctx, gfawk_pop_num(ctx, 1)); }
	;

s_while:
	T_WHILE                          { GFAWK_PUSH_IP(); }
		'(' expr ')'                   { gfawkc_addi(ctx, GFAWKI_POPJZ); GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 0); }
		statement                      { loop_pretest_jumpback(); }
	;

expr:
	  T_NUM                       { gfawkc_addi(ctx, GFAWKI_PUSH_NUM); gfawkc_addnum(ctx, $1); }
	| T_STRING                    { gfawkc_addi(ctx, GFAWKI_PUSH_STR); gfawkc_adds(ctx, $1); gfawk_free(ctx, $1); }
	| T_NIL                       { gfawkc_addi(ctx, GFAWKI_PUSH_NIL); }
	| var                         { gfawkc_addi(ctx, GFAWKI_PUSH_SYMVAL); }
	| '&' var                     /* done in var */
	| e_call
	| e_assign
	| '(' expr ')'                /* done implicitly by the parser */
	| expr T_EQ expr              { gfawkc_addi(ctx, GFAWKI_EQ); }
	| expr T_NEQ expr             { gfawkc_addi(ctx, GFAWKI_NEQ); }
	| expr T_GTEQ expr            { gfawkc_addi(ctx, GFAWKI_GTEQ); }
	| expr T_LTEQ expr            { gfawkc_addi(ctx, GFAWKI_LTEQ); }
	| expr '>' expr               { gfawkc_addi(ctx, GFAWKI_GT); }
	| expr '<' expr               { gfawkc_addi(ctx, GFAWKI_LT); }
	| expr T_IN var               { gfawkc_addi(ctx, GFAWKI_IN); }
	| e_trenary
	| e_or
	| e_and
	| expr '+' expr               { gfawkc_addi(ctx, GFAWKI_ADD); }
	| expr '-' expr               { gfawkc_addi(ctx, GFAWKI_SUB); }
	| expr '*' expr               { gfawkc_addi(ctx, GFAWKI_MUL); }
	| expr '/' expr               { gfawkc_addi(ctx, GFAWKI_DIV); }
	| expr '%' expr               { gfawkc_addi(ctx, GFAWKI_MOD); }
	| '-' expr                    { gfawkc_addi(ctx, GFAWKI_NEG); }
	| '+' expr                    /* a positive number is the same number, don't do anything */
	| '!' expr                    { gfawkc_addi(ctx, GFAWKI_NOT); }
	| expr '@' expr               { gfawkc_addi(ctx, GFAWKI_CONCAT); }
	| e_inc_dec
	;

maybe_expr:
	  expr
	| /* empty */                 { gfawkc_addi(ctx, GFAWKI_PUSH_NUM); gfawkc_addnum(ctx, 1); }
	;

var:
	T_ID          { gfawk_push_num(ctx, ctx->compiler.numidx); ctx->compiler.numidx = 0; }
		arridx
		{
			gfawkc_addi(ctx, GFAWKI_MAKE_SYMREF);
			gfawkc_addsymref(ctx, $1, ctx->compiler.numidx, 0);
			gfawkc_addnum(ctx, ctx->compiler.numidx);
			gfawk_free(ctx, $1);
			ctx->compiler.numidx = gfawk_pop_num(ctx, 1);
		}
	;

e_inc_dec:
	  var T_PP   { gfawkc_addi(ctx, GFAWKI_INCDEC); gfawkc_addnum(ctx, GFAWK_INCDEC_INC | GFAWK_INCDEC_POST); }
	| var T_MM   { gfawkc_addi(ctx, GFAWKI_INCDEC); gfawkc_addnum(ctx, GFAWK_INCDEC_POST); }
	| T_PP var   { gfawkc_addi(ctx, GFAWKI_INCDEC); gfawkc_addnum(ctx, GFAWK_INCDEC_INC); }
	| T_MM var   { gfawkc_addi(ctx, GFAWKI_INCDEC); gfawkc_addnum(ctx, 0); }
	;

arridx:
	  /* empty */
	| arridx '[' ']'           { ctx->compiler.numidx = -1; }
	| arridx '[' aix_expr ']'  { ctx->compiler.numidx++; }
	| arridx '.' T_ID          { ctx->compiler.numidx++; gfawkc_addi(ctx, GFAWKI_PUSH_STR); gfawkc_adds(ctx, $3); gfawk_free(ctx, $3); }
	| arridx '.' T_STRING      { ctx->compiler.numidx++; gfawkc_addi(ctx, GFAWKI_PUSH_STR); gfawkc_adds(ctx, $3); gfawk_free(ctx, $3); }
	;

aix_expr: /* array index expression */
	  expr
	| aix_expr ','  { parse_aix_expr(); }
		expr          { gfawkc_addi(ctx, GFAWKI_CONCAT); }
	;

e_call:
	expr '('                      { gfawk_push_num(ctx, ctx->compiler.numargs); ctx->compiler.numargs = 0; ctx->code.used--; /* remove push_symval on the func symref */ }
		call_arg ')'
		{
			size_t old_numargs = gfawk_pop_num(ctx, 1);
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

e_trenary:
	expr '?'  { gfawkc_addi(ctx, GFAWKI_POPJZ); GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 777); }
	expr ':'  { gfawkc_addi(ctx, GFAWKI_JMP); GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 888); }
	expr
		{
			size_t jmp1, jmp2;
			jmp2 = gfawk_pop_num(ctx, 1); jmp1 = gfawk_pop_num(ctx, 1);
			ctx->code.code[jmp1].data.num = jmp2+1;
			ctx->code.code[jmp2].data.num = GFAWK_CURR_IP();
		}
	;

/* lazy OR evaluation */
e_or:
	expr T_OR             { lazy_binop1(ctx, 1); }
		expr                { lazy_binop2(ctx, 1); }
	;

/* lazy AND evaluation */
e_and:
	expr T_AND             { lazy_binop1(ctx, 0); }
		expr                 { lazy_binop2(ctx, 0); }
	;

e_assign:
	  var '=' expr     { gfawkc_addi(ctx, GFAWKI_SET); gfawkc_addi(ctx, GFAWKI_PUSH_SYMVAL); }
	| var T_PLEQ { gfawkc_addi(ctx, GFAWKI_PUSH_TOPVAR); } expr  { gfawkc_addi(ctx, GFAWKI_ADD); gfawkc_addi(ctx, GFAWKI_SET); }
	| var T_MIEQ { gfawkc_addi(ctx, GFAWKI_PUSH_TOPVAR); } expr  { gfawkc_addi(ctx, GFAWKI_SUB); gfawkc_addi(ctx, GFAWKI_SET); }
	| var T_MUEQ { gfawkc_addi(ctx, GFAWKI_PUSH_TOPVAR); } expr  { gfawkc_addi(ctx, GFAWKI_MUL); gfawkc_addi(ctx, GFAWKI_SET); }
	| var T_DIEQ { gfawkc_addi(ctx, GFAWKI_PUSH_TOPVAR); } expr  { gfawkc_addi(ctx, GFAWKI_DIV); gfawkc_addi(ctx, GFAWKI_SET); }
	| var T_MOEQ { gfawkc_addi(ctx, GFAWKI_PUSH_TOPVAR); } expr  { gfawkc_addi(ctx, GFAWKI_MOD); gfawkc_addi(ctx, GFAWKI_SET); }
	;

%%

GFAWK_API void gfawk_error(gfawk_ctx_t *ctx, gfawk_STYPE tok, const char *msg) { libgfawk_error(ctx, msg, ctx->parser.isp->fn, ctx->parser.isp->line+1, ctx->parser.isp->col+1); }

GFAWK_API int gfawk_lex_gfawk(gfawk_STYPE *lval, gfawk_ctx_t *ctx);
GFAWK_API int gfawk_parse_gfawk(gfawk_ctx_t *ctx) { gfawk_parser_loop(gfawk_yyctx_t, gfawk_STYPE, gfawk_lex_gfawk, gfawk_parse, ctx, gfawk_RES_NEXT, gfawk_RES_DONE); }
