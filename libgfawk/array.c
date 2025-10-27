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
#include <stdarg.h>
#include <glib.h>
#include "array.h"
#include "str.h"
#include "execute.h"
#include "symtab.h"

#define keyconv(i, n, s, isnum) \
	if ((i)->type == GFAWK_NUM)          { isnum = 1; n = (i)->data.num; } \
	else if ((i)->type == GFAWK_STRNUM)  { isnum = 1; n = (i)->data.str->num; } \
	else if ((i)->type == GFAWK_NIL)     { isnum = 0; s = "\001NIL\001"; } \
	else if ((i)->type == GFAWK_STR)     { isnum = 0; s = (i)->data.str->str; } \
	else abort();

static guint arrhash(gconstpointer k)
{
	int isnum;
	gfawk_num_t n;
	const char *s;

	keyconv((const gfawk_arridx_t *)k, n, s, isnum);

	return isnum ? n : strhash(s);
}

static gboolean arrkeyeq(gconstpointer k1, gconstpointer k2)
{
	gfawk_num_t n1, n2;
	int isnum1 = 0, isnum2 = 0;
	const char *s1 = NULL, *s2 = NULL;

	keyconv((const gfawk_arridx_t *)k1, n1, s1, isnum1);
	keyconv((const gfawk_arridx_t *)k2, n2, s2, isnum2);

	if (isnum1 && isnum2)    return n1 == n2;
	if (!isnum1 && !isnum2)  return !strcmp(s1, s2);
	return 0;
}

GFAWK_API void gfawk_array_init(gfawk_ctx_t *ctx, gfawk_cell_t *dst)
{
    if (!dst) return;

    dst->data.arr = gfawk_calloc(ctx, sizeof(gfawk_arr_t), 1);
    if (dst->data.arr == NULL) {
        dst->type = GFAWK_NIL;
        return;
    }

    dst->data.arr->refco = 1;
    dst->data.arr->destroying = 0;

    dst->data.arr->hash = g_hash_table_new_full(
        g_str_hash,                
        g_str_equal,     
        g_free,                    
        (GDestroyNotify)gfawk_cell_free 
    );

    /* Mark the cell as an array */
    dst->type = GFAWK_ARRAY;
}

GFAWK_API void gfawk_array_free(gfawk_ctx_t *ctx, gfawk_cell_t *dst)
{
    if (!dst || !dst->data.arr)
        return;

    if (dst->data.arr->destroying)
        return;

    dst->data.arr->destroying = 1;

    dst->data.arr->refco--;
    if (dst->data.arr->refco == 0) {
        if (dst->data.arr->hash) {
            GHashTableIter iter;
            gpointer key, value;

            g_hash_table_iter_init(&iter, dst->data.arr->hash);
            while (g_hash_table_iter_next(&iter, &key, &value)) {
                gfawk_arridx_t *idx = (gfawk_arridx_t *)key;
                
                if ((idx->type == GFAWK_STR) || (idx->type == GFAWK_STRNUM))
                    gfawk_str_free(ctx, idx->data.str);

                gfawk_cell_free(ctx, value);
                g_free(value);

                g_free(idx);
            }

            /* Destroy the hash table */
            g_hash_table_destroy(dst->data.arr->hash);
            dst->data.arr->hash = NULL;
        }

        g_free(dst->data.arr);
        dst->data.arr = NULL;
        dst->type = GFAWK_NIL;
    } else {
        dst->data.arr->destroying = 0;
    }
}

GFAWK_API gfawk_arridx_t *gfawk_array_dump_list(gfawk_ctx_t *ctx, gfawk_cell_t *arrcell, size_t *out_len)
{
    if ((arrcell == NULL) || (arrcell->type != GFAWK_ARRAY)) {
        if (out_len) *out_len = 0;
        return NULL;
    }

    size_t len = g_hash_table_size(arrcell->data.arr->hash);
    if (out_len) *out_len = len;

    gfawk_arridx_t *list = gfawk_malloc(ctx, sizeof(gfawk_arridx_t) * len);
    if (list == NULL) return NULL;

    GHashTableIter iter;
    gpointer key, value;
    size_t n = 0;

    g_hash_table_iter_init(&iter, arrcell->data.arr->hash);
    while (g_hash_table_iter_next(&iter, &key, &value) && n < len) {
        gfawk_arridx_t *idx = (gfawk_arridx_t *)key;

        list[n].type = idx->type;
        if ((idx->type == GFAWK_STR) || (idx->type == GFAWK_STRNUM)) {
            list[n].data.str = gfawk_str_dup(ctx, idx->data.str);
            if (list[n].data.str == NULL) {
                list[n].type = GFAWK_NIL;
                ctx->exec.error = 1;
            }
        } else if (idx->type != GFAWK_NIL) {
            list[n].data.num = idx->data.num;
        }

        n++;
    }

    return list;
}

GFAWK_API gfawk_cell_t *gfawk_array_resolve_c(gfawk_ctx_t *ctx, int create, gfawk_cell_t *arrcell, ...)
{
	gfawk_symref_t sr;
	gfawk_arridx_t idx[64];
	va_list ap;
	int n;

	sr.ref.global = arrcell; sr.is_local = 0;
	sr.idx_len = 1; sr.idx = idx;

	va_start(ap, arrcell);
	for(n = 0; n < sizeof(idx)/sizeof(idx[0]); n++) {
  idx[n].type = (gfawk_celltype_t)va_arg(ap, int); /* gfawk_celltype_t is passed but that's normally passed as int */
		switch(idx[n].type) {
			case GFAWK_NIL: va_end(ap); return gfawk_symtab_deref(ctx, &sr, create, NULL);
			case GFAWK_NUM: idx[n].data.num = va_arg(ap, gfawk_num_t); break;
			case GFAWK_STR: idx[n].data.str = gfawk_str_new_from_literal(ctx, va_arg(ap, char *), -1); if (idx[n].data.str == NULL) goto err; break;
			default: goto err;
		}
	}

	err:; va_end(ap);
	/* too many indices */
	return NULL;
}
