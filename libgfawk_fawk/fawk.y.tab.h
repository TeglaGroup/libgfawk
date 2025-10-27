#ifndef _gfawk__defines_h_
#define _gfawk__defines_h_

typedef short gfawk_int_t;
#define gfawk_chr yyctx->chr
#define gfawk_val yyctx->val
#define gfawk_lval yyctx->lval
#define gfawk_stack yyctx->stack
#define gfawk_debug yyctx->debug
#define gfawk_nerrs yyctx->nerrs
#define gfawk_errflag yyctx->errflag
#define gfawk_state yyctx->state
#define gfawk_yyn yyctx->yyn
#define gfawk_yym yyctx->yym
#define gfawk_jump yyctx->jump
#line 2 "gfawk.y"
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
#line 46 "gfawk.y"
typedef union gfawk_tokunion_u {
	char *str;
	gfawk_num_t num;
} gfawk_tokunion_t;
typedef gfawk_tokunion_t gfawk_STYPE;


#define T_FUNCTION 257
#define T_EQ 258
#define T_NEQ 259
#define T_GTEQ 260
#define T_LTEQ 261
#define T_PLEQ 262
#define T_MIEQ 263
#define T_MUEQ 264
#define T_DIEQ 265
#define T_MOEQ 266
#define T_NIL 267
#define T_IF 268
#define T_ELSE 269
#define T_FOR 270
#define T_IN 271
#define T_DO 272
#define T_WHILE 273
#define T_RETURN 274
#define T_ID 275
#define T_STRING 276
#define T_NUM 277
#define T_OR 278
#define T_AND 279
#define T_MM 280
#define T_PP 281
#define gfawk_ERRCODE 256

#ifndef gfawk_INITSTACKSIZE
#define gfawk_INITSTACKSIZE 200
#endif

typedef struct {
	unsigned stacksize;
	gfawk_int_t *s_base;
	gfawk_int_t *s_mark;
	gfawk_int_t *s_last;
	gfawk_STYPE *l_base;
	gfawk_STYPE *l_mark;
#if gfawk_DEBUG
	int debug;
#endif
} gfawk_STACKDATA;

typedef struct {
	int errflag;
	int chr;
	gfawk_STYPE val;
	gfawk_STYPE lval;
	int nerrs;
	int yym, yyn, state;
	int jump;
	int stack_max_depth;
	int debug;

	/* variables for the parser stack */
	gfawk_STACKDATA stack;
} gfawk_yyctx_t;

typedef enum { gfawk_RES_NEXT, gfawk_RES_DONE, gfawk_RES_ABORT } gfawk_res_t;

GFAWK_API int gfawk_parse_init(gfawk_yyctx_t *yyctx);
GFAWK_API gfawk_res_t gfawk_parse(gfawk_yyctx_t *yyctx, gfawk_ctx_t *ctx, int tok, gfawk_STYPE *lval);
GFAWK_API void gfawk_error(gfawk_ctx_t *ctx, gfawk_STYPE tok, const char *msg);


#endif /* _gfawk__defines_h_ */
