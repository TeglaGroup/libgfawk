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

#include <stdlib.h>
#include <string.h>
#include "libgfawk.h"
#include "execute.h"
#include "symtab.h"
#include "str.h"

static gfawk_code_t *grow(gfawk_ctx_t *ctx)
{
	if (ctx->code.used >= ctx->code.alloced) {
		gfawk_code_t *c;
		ctx->code.alloced += 1024;
		if ((c = gfawk_realloc(ctx, ctx->code.code, ctx->code.alloced * sizeof(gfawk_code_t))) == NULL) { ctx->code.alloced = 0; return NULL; }
		ctx->code.code = c;
	}
	ctx->code.code[ctx->code.used].line = ctx->parser.isp->line+1;
	return &ctx->code.code[ctx->code.used++];
}

GFAWK_API void gfawkc_addi(gfawk_ctx_t *ctx, gfawk_ins_t ins)
{
	gfawk_code_t *i = grow(ctx); if (i == NULL) { return; }
	i->type = GFAWKC_INS;
	i->data.ins = ins;
}

GFAWK_API void gfawkc_addcs(gfawk_ctx_t *ctx, const char *s)
{
	gfawk_code_t *i = grow(ctx); if (i == NULL) { return; }
	i->type = GFAWKC_CSTR;
	i->data.cstr = s;
}

GFAWK_API void gfawkc_adds(gfawk_ctx_t *ctx, const char *s)
{
	gfawk_code_t *i = grow(ctx); if (i == NULL) { return; }
	i->data.str = gfawk_str_new_from_literal(ctx, s, -1);
	i->type = (i->data.str == NULL) ? GFAWKC_NUM : GFAWKC_STR;
}

GFAWK_API void gfawkc_addnum(gfawk_ctx_t *ctx, gfawk_num_t num)
{
	gfawk_code_t *i = grow(ctx); if (i == NULL) { return; }
	i->type = GFAWKC_NUM;
	i->data.num = num;
}

GFAWK_API int gfawkc_addsymref(gfawk_ctx_t *ctx, const char *name, int isarr, int stack_from)
{
	gfawk_code_t *i;
	gfawk_cell_t *c;
	int n, offs;

	for(n = stack_from, offs = -ctx->fp-1+stack_from; n < ctx->fp; n++,offs++) {
		c = gfawk_peek(ctx, n);
		g_assert (c->type == GFAWK_STR);
		if (strcmp(name, c->data.str->str) == 0) {
			i = grow(ctx); if (i == NULL) { return -1; }
			i->type = GFAWKC_SYMREF;
			i->data.symref = gfawk_calloc(ctx, sizeof(gfawk_symref_t), 1); if (i->data.symref == NULL) return -1;
			i->data.symref->is_local = 1;
			i->data.symref->ref.local = offs-1;
			return 0;
		}
	}

	/* global variable */
	if ((c = gfawk_symtab_regvar(ctx, name, isarr ? GFAWK_ARRAY : GFAWK_SCALAR)) == NULL)
		return -1;

	i = grow(ctx); if (i == NULL) { return -1; }
	i->type = GFAWKC_SYMREF;
	i->data.symref = gfawk_calloc(ctx, sizeof(gfawk_symref_t), 1); if (i->data.symref == NULL) return -1;
/*	i->data.symref->is_local = 0; - this was set in gfawk_calloc() above */
	i->data.symref->ref.global = c;

	return 0;
}
