/*
libgfawk - A function-only AWK dialect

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

#include <stdlib.h>
#include "libgfawk.h"
#include "builtin.h"
#include "array.h"
#include "str.h"
#include "symtab.h"
#include "execute.h"
#include "cast.h"
#include <genht/hash.h>
#include "genregex_se.c"

static unsigned gfawk_re_ptrhash(const void *k) {
 const unsigned long n = (const unsigned long)k;
 return (n >> 2) ^ (n >> 12);
}
static int gfawk_re_ptrkeyeq(const void *a, const void *b) { return a == b; }

static void regexp_str_free_cb(gfawk_pkg_t *pkg, gfawk_ctx_t *ctx, gfawk_str_t *str)
{
	htpp_t *cache = pkg->data[0].ptr;
	gfawk_re_t *re = htpp_pop(cache, str);
	if (re != NULL)
		gfawk_re_free(re);
}

static void regexp_uninit_cb(gfawk_pkg_t *pkg, gfawk_ctx_t *ctx)
{
	htpp_t *cache = pkg->data[0].ptr;
	htpp_uninit(cache);
	gfawk_free(ctx, cache);
}

static htpp_t *get_cache(gfawk_ctx_t *ctx)
{
	gfawk_pkg_t *pkg;
	for(pkg = ctx->pkg_head; pkg != NULL; pkg = pkg->next)
		if (pkg->uninit_cb == regexp_uninit_cb)
			return pkg->data[0].ptr;
	return NULL;
}

#define cache_str(S) \
	re = htpp_get(cache, S->data.str); \
	if (re == NULL) htpp_set(cache, S->data.str, re = gfawk_re_comp(S->data.str->str));

#define set_arr_str(arr, idx, string, string_len) \
	do { \
		gfawk_cell_t *elem = gfawk_array_resolve_c(ctx, 1, arr, GFAWK_NUM, (gfawk_num_t)idx, GFAWK_NIL); \
		if (string_len != 0) { elem->type = GFAWK_STR; elem->data.str = gfawk_str_new_from_literal(ctx, string, string_len); } \
		else elem->type = GFAWK_NIL; \
	} while(0)

static void gfawk_regexp_match(gfawk_ctx_t *ctx, const char *fname, int argc, gfawk_cell_t *retval)
{
	htpp_t *cache = get_cache(ctx);
	gfawk_re_t *re;
	gfawk_cell_t *opat = NULL, *oaddr = NULL;
	int n;

	if ((argc < 2) || (argc > 4) || (GFAWK_CFUNC_ARG(1)->type != GFAWK_STR))
		return;

	if (gfawk_cast_to_str(ctx, GFAWK_CFUNC_ARG(0)) != 0)
		return;

	if (argc > 2) {
		opat = GFAWK_CFUNC_ARG(2);
		if (opat->type != GFAWK_ARRAY)
			return;
	}

	if (argc > 3) {
		oaddr = GFAWK_CFUNC_ARG(3);
		if (oaddr->type != GFAWK_ARRAY)
			return;
	}

	cache_str(GFAWK_CFUNC_ARG(1));

	retval->type = GFAWK_NUM;
	retval->data.num = gfawk_re_exec(re, GFAWK_CFUNC_ARG(0)->data.str->str);

	if (opat != NULL) {
		for(n = 0; n < MAXTAG; n++) {
			if (re->bopat[n] != NULL) {
				set_arr_str(opat, n, re->bopat[n], re->eopat[n]-re->bopat[n]);
			}
		}
	}

	if (oaddr != NULL) {
		for(n = 0; n < MAXTAG; n++) {
			if (re->bopat[n] != NULL) {
				gfawk_cell_t *elem = gfawk_array_resolve_c(ctx, 1, oaddr, GFAWK_NUM, (gfawk_num_t)(n*2), GFAWK_NIL);
				elem->type = GFAWK_NUM; elem->data.num = re->bopat[n] - re->bol;
				elem = gfawk_array_resolve_c(ctx, 1, oaddr, GFAWK_NUM, (gfawk_num_t)(n*2+1), GFAWK_NIL);
				elem->type = GFAWK_NUM; elem->data.num = re->eopat[n] - re->bopat[n];
			}
		}
	}
}

static void gfawk_regexp_sub(gfawk_ctx_t *ctx, const char *fname, int argc, gfawk_cell_t *retval)
{
	htpp_t *cache = get_cache(ctx);
	gfawk_re_t *re;
	gfawk_cell_t *str, *v, *arr;
	int first_only;
	char *dst;

	if (argc != 3)
		return;

	if ((gfawk_cast_to_str(ctx, GFAWK_CFUNC_ARG(0)) != 0) || (gfawk_cast_to_str(ctx, GFAWK_CFUNC_ARG(1)) != 0))
		return;

	first_only = (fname[0] != 'g');

	cache_str(GFAWK_CFUNC_ARG(0));

	v = GFAWK_CFUNC_ARG(2);
	if (v->type == GFAWK_SYMREF) {
		if (((str = gfawk_symtab_deref(ctx, &v->data.symref, 0, &arr)) == NULL) || ((str->type != GFAWK_STR) && (str->type != GFAWK_STRNUM)))
			return;
		
		retval->type = GFAWK_NUM;
		retval->data.num = gfawk_re_subst(re, &dst, str->data.str->str, GFAWK_CFUNC_ARG(1)->data.str->str, first_only);
		gfawk_str_free(ctx, str->data.str);
		str->type = GFAWK_STR;
		str->data.str = gfawk_str_new_from_literal(ctx, dst, -1);
	}
	else {
		if (gfawk_cast_to_str(ctx, v) != 0)
			return;
		gfawk_re_subst(re, &dst, v->data.str->str, GFAWK_CFUNC_ARG(1)->data.str->str, first_only);
		retval->type = GFAWK_STR;
		retval->data.str = gfawk_str_new_from_literal(ctx, dst, -1);
	}
}

static void gfawk_regexp_split(gfawk_ctx_t *ctx, const char *fname, int argc, gfawk_cell_t *retval)
{
	htpp_t *cache = get_cache(ctx);
	gfawk_re_t *re;
	gfawk_cell_t *arr;
	const char *s;
	long n;

	if (argc != 3)
		return;

	if ((gfawk_cast_to_str(ctx, GFAWK_CFUNC_ARG(0)) != 0) || (GFAWK_CFUNC_ARG(1)->type != GFAWK_ARRAY) || (gfawk_cast_to_str(ctx, GFAWK_CFUNC_ARG(2)) != 0))
		return;

	s = GFAWK_CFUNC_ARG(0)->data.str->str;
	arr = GFAWK_CFUNC_ARG(1);

	if (GFAWK_CFUNC_ARG(2)->data.str->str[0] == '\0') { /* empty string: every char is a separate elem */
		for(n = (fname[5] != '0'); *s != '\0'; n++,s++)
			set_arr_str(arr, n, s, 1);
	}
	else { /* split by regex */
		cache_str(GFAWK_CFUNC_ARG(2));
		for(n = (fname[5] != '0'); (*s != '\0') && (gfawk_re_exec(re, s) > 0); n++) {
			if (re->eopat[0] == re->bol) { re->bopat[0]++; re->eopat[0]++; } /* avoid infinite loop for broken pattern */
			set_arr_str(arr, n, s, re->bopat[0]-re->bol);
			s = re->eopat[0];
		}

		set_arr_str(arr, n, s, -1);
		n++;
	}
	retval->type = GFAWK_NUM; retval->data.num = n - (fname[5] != '0');
}

GFAWK_API int gfawk_regexp_init(gfawk_ctx_t *ctx)
{
	gfawk_pkg_t *pkg;
	htpp_t *cache;

	pkg = gfawk_calloc(ctx, sizeof(gfawk_pkg_t), 1);
	if (pkg == NULL) return -1;
	pkg->next = ctx->pkg_head;
	ctx->pkg_head = pkg;

	pkg->str_free_cb = regexp_str_free_cb;
	pkg->uninit_cb = regexp_uninit_cb;
	htpp_init(pkg->data[0].ptr = cache = gfawk_malloc(ctx, sizeof(htpp_t)), gfawk_re_ptrhash, gfawk_re_ptrkeyeq);
	if (cache == NULL) {
		free(pkg);
		return -1;
	}

	gfawk_symtab_regcfunc(ctx, "match",  gfawk_regexp_match);
	gfawk_symtab_regcfunc(ctx, "sub",    gfawk_regexp_sub);
	gfawk_symtab_regcfunc(ctx, "gsub",   gfawk_regexp_sub);
	gfawk_symtab_regcfunc(ctx, "split",  gfawk_regexp_split);
	gfawk_symtab_regcfunc(ctx, "split0", gfawk_regexp_split);

	return 0;
}
