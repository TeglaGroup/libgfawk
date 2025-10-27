/*
libgfawk - A function-only AWK dialect

Copyright (c) 2017..2019 Tibor 'Igor2' Palinkas. All rights reserved.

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

#include <stdio.h>
#include "libgfawk.h"
#include "builtin.h"
#include "str.h"
#include "symtab.h"
#include "execute.h"
#include "cast.h"

static void gfawk_bi_int(gfawk_ctx_t *ctx, const char *fname, int argc, gfawk_cell_t *retval)
{
	if (argc == 1) {
		gfawk_cell_cpy(ctx, retval, GFAWK_CFUNC_ARG(0));
		gfawk_cast_to_num(ctx, retval);
		retval->data.num = (long)retval->data.num;
	}
}

static void gfawk_bi_length(gfawk_ctx_t *ctx, const char *fname, int argc, gfawk_cell_t *retval)
{
	if (argc == 1) {
		gfawk_cell_t *v = GFAWK_CFUNC_ARG(0);

		switch(v->type) {
			case GFAWK_STR:
			case GFAWK_STRNUM:
				retval->data.num = v->data.str->used;
				break;
			case GFAWK_ARRAY:
				retval->data.num = v->data.arr->hash.used;
				break;
			case GFAWK_NIL:
			case GFAWK_NUM: /* there is no reason to do anything for num: it can be casted to str in the call */
			case GFAWK_FUNC:
			case GFAWK_SYMREF:
			case GFAWK_CCALL_RET:
				return; /* NIL for invalid types */
		}
		retval->type = GFAWK_NUM;
	}
}

static void gfawk_bi_delete(gfawk_ctx_t *ctx, const char *fname, int argc, gfawk_cell_t *retval)
{
	int n;
	for(n = 0; n < argc; n++) {
		gfawk_cell_t *arr, *item, *v = GFAWK_CFUNC_ARG(n);
		if (v->type == GFAWK_SYMREF) {
			if ((item = gfawk_symtab_deref(ctx, &v->data.symref, 0, &arr)) == NULL)
				continue;
			if (arr != NULL)
				htpp_pop(&arr->data.arr->hash, &v->data.symref.idx[v->data.symref.idx_len-1]);
			gfawk_cell_free(ctx, item);
		}
	}
}

static void gfawk_bi_isarray(gfawk_ctx_t *ctx, const char *fname, int argc, gfawk_cell_t *retval)
{
	gfawk_cell_t *arr, *v = GFAWK_CFUNC_ARG(0);

	retval->type = GFAWK_NUM; retval->data.num = 0;
	if (v->type == GFAWK_SYMREF) {
		if (gfawk_symtab_deref(ctx, &v->data.symref, 0, &arr) == NULL) return;
		if (arr != NULL) retval->data.num = 1;
	} else if (v->type == GFAWK_ARRAY) retval->data.num = 1;
}

static void gfawk_bi_print_cell(gfawk_ctx_t *ctx, const char *fname, int argc, gfawk_cell_t *retval)
{
#ifndef GFAWK_DISABLE_GFAWK_PRINT
	int n;
	for(n = 0; n < argc; n++) {
		gfawk_dump_cell(GFAWK_CFUNC_ARG(n), fname[10] == '_');
		printf(n == argc-1 ? "\n" : " ");
	}
#endif
}


static void gfawk_bi_substr(gfawk_ctx_t *ctx, const char *fname, int argc, gfawk_cell_t *retval)
{
	gfawk_cell_t *str = GFAWK_CFUNC_ARG(0), *from = GFAWK_CFUNC_ARG(1), *len, dummy;

	if ((argc != 2) && (argc != 3)) return;

	gfawk_cast_to_str(ctx, str); gfawk_cast_to_num(ctx, from);
	if (argc > 2) { len = GFAWK_CFUNC_ARG(2); gfawk_cast_to_num(ctx, len); } else { len = &dummy; len->data.num = str->data.str->used; }

	if (--from->data.num < 0) from->data.num = 0;
	if (from->data.num > str->data.str->used) from->data.num = str->data.str->used;

	retval->type = GFAWK_STR; retval->data.str = gfawk_str_new_from_literal(ctx, str->data.str->str + (long)from->data.num, len->data.num);
}

GFAWK_API int gfawk_builtin_init(gfawk_ctx_t *ctx)
{
	gfawk_cell_t *vs = gfawk_symtab_regvar(ctx, "SUBSEP", GFAWK_SCALAR), *vv = gfawk_symtab_regvar(ctx, "GFAWK_API_VER", GFAWK_SCALAR);
	if ((vs == NULL) || (vv == NULL)) return -1;
	vs->type = GFAWK_STR; vs->data.str = gfawk_str_new_from_literal(ctx, "\034", -1); if (vs->data.str == NULL) return -1;
	vv->type = GFAWK_NUM; vv->data.num = GFAWK_API_VER;

	gfawk_symtab_regcfunc(ctx, "int", gfawk_bi_int);
	gfawk_symtab_regcfunc(ctx, "length", gfawk_bi_length);
	gfawk_symtab_regcfunc(ctx, "delete", gfawk_bi_delete);
	gfawk_symtab_regcfunc(ctx, "isarray", gfawk_bi_isarray);
	gfawk_symtab_regcfunc(ctx, "gfawk_print_cell", gfawk_bi_print_cell);
	gfawk_symtab_regcfunc(ctx, "gfawk_print", gfawk_bi_print_cell);
	gfawk_symtab_regcfunc(ctx, "substr", gfawk_bi_substr);
	return 0;
}
