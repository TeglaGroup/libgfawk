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
#include <stdio.h>
#include <string.h>
#include <genht/hash.h>
#include "libgfawk.h"
#include "builtin.h"
#include "str.h"
#include "execute.h"

GFAWK_API void gfawk_close_include(gfawk_ctx_t *ctx, gfawk_src_t *src)
{
	if (src->fn == NULL) return;
	if (ctx->parser.include != NULL) ctx->parser.include(ctx, src, 0, NULL);
	gfawk_free(ctx, src->fn); src->fn = NULL;
}

GFAWK_API void gfawk_init(gfawk_ctx_t *ctx)
{
	memset(ctx, 0, sizeof(gfawk_ctx_t));
	htsp_init(&ctx->symtab, strhash, strkeyeq);
	gfawk_builtin_init(ctx);
	ctx->parser.isp = &ctx->parser.include_stack[0];
}

GFAWK_API void gfawk_uninit(gfawk_ctx_t *ctx)
{
	gfawk_src_t *src;
	size_t n;
	htsp_entry_t *e;

	/* free the stack */
	gfawk_reset(ctx);
	for(n = 0; n < ctx->stack.used; n++)
		gfawk_free(ctx, ctx->stack.page[n]);
	gfawk_free(ctx, ctx->stack.page);

	/* free globals */
	for (e = htsp_first(&ctx->symtab); e; e = htsp_next(&ctx->symtab, e)) {
		gfawk_free(ctx, e->key);
		gfawk_cell_free(ctx, e->value);
		gfawk_free(ctx, e->value);
	}

	htsp_uninit(&ctx->symtab);

	/* free the bytecode and attached constants */
	for(n = 0; n < ctx->code.used; n++) {
		switch(ctx->code.code[n].type) {
			case GFAWKC_INS: case GFAWKC_NUM: case GFAWKC_CSTR: break;
			case GFAWKC_STR: gfawk_str_free(ctx, ctx->code.code[n].data.str); break;
			case GFAWKC_SYMREF:
				gfawk_free(ctx, ctx->code.code[n].data.symref->idx);
				gfawk_free(ctx, ctx->code.code[n].data.symref);
				break;
		}
	}
	gfawk_free(ctx, ctx->code.code);
	gfawk_free(ctx, ctx->parser.buff);

	/* in case of an error exit, there may be files left open */
	for(src = ctx->parser.include_stack; src <= ctx->parser.isp; src++) gfawk_close_include(ctx, src);

	GFAWK_PKG_CALL(ctx, p->uninit_cb, (p, ctx)); GFAWK_PKG_CALL(ctx, free, (p));
}

GFAWK_API char *gfawk_strdup(gfawk_ctx_t *ctx, const char *s)
{
	size_t l = strlen(s);
	char *ret = gfawk_malloc(ctx, l+1);
	if (ret != NULL) memcpy(ret, s, l+1);
	return ret;
}

GFAWK_API void gfawk_errbuff(gfawk_ctx_t *ctx, size_t len)
{
	if (len > ctx->errbuff_alloced) {
		gfawk_free(ctx, ctx->errbuff);
		ctx->errbuff_alloced = len;
		ctx->errbuff = gfawk_malloc(ctx, len);
	}
	if (ctx->errbuff != NULL) *ctx->errbuff = '\0';
}

GFAWK_API void gfawk_dump_cell(gfawk_cell_t *cell, int verbose)
{
	switch(cell->type) {
		case GFAWK_NUM:    if (verbose) printf("NUM:{"GFAWK_NUM_PRINTF_FMT"}", cell->data.num); else printf(GFAWK_NUM_PRINTF_FMT, cell->data.num); return;
		case GFAWK_STR:    if (verbose) printf("STR:{'%s' (ref=%ld, len=%ld/%ld)}", cell->data.str->str, (long)cell->data.str->refco, (long)cell->data.str->used, (long)cell->data.str->alloced); else printf("%s", cell->data.str->str); return;
		case GFAWK_STRNUM: if (verbose) printf("STRNUM:{"GFAWK_NUM_PRINTF_FMT" '%s' (ref=%ld, len=%ld/%ld)}", cell->data.str->num, cell->data.str->str, (long)cell->data.str->refco, (long)cell->data.str->used, (long)cell->data.str->alloced); else printf("%s", cell->data.str->str); return;
		case GFAWK_ARRAY:  printf("ARRAY:{uid=%ld len=%ld}", cell->data.arr->uid, (long)cell->data.arr->hash.used); return;
		case GFAWK_FUNC:   printf("FUNC:{%s}", cell->data.func.name); return;
#warning TODO: refine this
		case GFAWK_SYMREF: printf("SYMREF"); return;
		case GFAWK_CCALL_RET: printf("CCAL_RET"); return;
		case GFAWK_NIL:    printf("NIL"); return;
	}
	printf("<invalid cell>");
}
