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
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <genht/hash.h>
#include "libgfawk.h"
#include "execute.h"
#include "symtab.h"
#include "str.h"
#include "cast.h"

extern FILE *fdopen(int fd, const char *mode);

static void stdio_uninit_cb(gfawk_pkg_t *pkg, gfawk_ctx_t *ctx)
{
	htpp_t *files = pkg->data[0].ptr;
	htpp_entry_t *e;
	for(e = htpp_first(files); e != NULL; e = htpp_next(files, e)) {
		fclose(e->value);
		gfawk_free(ctx, e->key);
	}
	htpp_uninit(files);
	gfawk_free(ctx, files);
}

static gfawk_pkg_t *get_pkg(gfawk_ctx_t *ctx)
{
	gfawk_pkg_t *pkg;
	for(pkg = ctx->pkg_head; pkg != NULL; pkg = pkg->next)
		if (pkg->uninit_cb == stdio_uninit_cb)
			return pkg;
	return NULL;
}


static FILE *gfawk_fopen(gfawk_ctx_t *ctx, const char *fn, const char *mode)
{
	FILE *f;
	htpp_t *files;
	gfawk_pkg_t *pkg;

	if (*fn == '/') {
		if (strcmp(fn, "/dev/stdin") == 0) return stdin;
		if (strcmp(fn, "/dev/stdout") == 0) return stdout;
		if (strcmp(fn, "/dev/stderr") == 0) return stderr;
	}

	/* look up already open file */
	pkg = get_pkg(ctx);
	if (pkg == NULL) return NULL;
	files = pkg->data[0].ptr;
	if (files == NULL) return NULL;
	f = htpp_get(files, fn);
	if (f != NULL) return f;

	/* open and remember */
	if ((*fn == '/') && (strncmp(fn, "/dev/fd/", 8) == 0))
		f = fdopen(atoi(fn+8), mode);
	else
		f = fopen(fn, mode);
	if (f == NULL) return NULL;
	htpp_set(files, gfawk_strdup(ctx, fn), f);
	return f;
}

static void gfawk_fclose(gfawk_ctx_t *ctx, const char *fname, int argc, gfawk_cell_t *retval)
{
	htpp_entry_t *e;
	gfawk_pkg_t *pkg;
	htpp_t *files;

	if ((argc != 1) || (GFAWK_CFUNC_ARG(0)->type != GFAWK_STR)) return;

	pkg = get_pkg(ctx);
	if (pkg == NULL) return;
	files = pkg->data[0].ptr;

	/* single-c version of gfawk doens't have popentry() or getentry() */
	for(e = htpp_first(files); e != NULL; e = htpp_next(files, e)) {
		if (strcmp(e->key, GFAWK_CFUNC_ARG(0)->data.str->str) == 0) {
			fclose(e->value);
/*			gfawk_free(ctx, e->key);*/
			htpp_pop(files, e->key);
			break;
		}
	}
}

#define APPEND(c) \
do { \
	if (s == NULL) { \
		s = gfawk_malloc(ctx, sizeof(gfawk_str_t) + 64); \
		s->used = 0; \
		s->alloced = 64; \
	} \
	else if (s->used >= s->alloced) { \
		if (s->alloced < 2048) s->alloced *= 2; \
		else s->alloced += 1024; \
		s = gfawk_realloc(ctx, s, sizeof(gfawk_str_t) + s->alloced+1); \
	} \
	s->str[s->used++] = c; \
} while(0)

static void gfawk_fgetline(gfawk_ctx_t *ctx, const char *fname, int argc, gfawk_cell_t *retval)
{
	gfawk_str_t *s = NULL;
	FILE *f;

	if ((argc < 1) || (argc > 2) || (GFAWK_CFUNC_ARG(0)->type != GFAWK_STR))
		goto ret_eof;

	if ((argc > 1) && (GFAWK_CFUNC_ARG(1)->type != GFAWK_STR))
		goto ret_eof;

	f = gfawk_fopen(ctx, GFAWK_CFUNC_ARG(0)->data.str->str, "r");
	if ((f == NULL) || (feof(f)))
		goto ret_eof;

	for(;;) {
		int c =fgetc(f);

		if (c == EOF) break;
		if (argc > 1) {
			if (strchr(GFAWK_CFUNC_ARG(1)->data.str->str, c) != NULL) break;
		}
		else if (c == '\n')
			break;
		APPEND(c);
	}

	if (s == NULL)
		return; /* nil */

	s->str[s->used++] = '\0';
	s->refco = 1;
	retval->type = GFAWK_STR;
	retval->data.str = s;
	return;

	ret_eof:;
	{
		gfawk_pkg_t *pkg = get_pkg(ctx);
		if (pkg == NULL) return;
		memcpy(retval, pkg->data[1].ptr, sizeof(gfawk_cell_t));
		retval->data.str->refco++;
	}
}

static void gfawk_fprintf(gfawk_ctx_t *ctx, const char *fname, int argc, gfawk_cell_t *retval)
{
	FILE *f;
	const char *fmt;
	int curr = 2;
	gfawk_cell_t *ac;

	if ((argc < 2) || (GFAWK_CFUNC_ARG(0)->type != GFAWK_STR) || (GFAWK_CFUNC_ARG(1)->type != GFAWK_STR)) return;

	f = gfawk_fopen(ctx, GFAWK_CFUNC_ARG(0)->data.str->str, "w");
	if (f == NULL)
		return;

	for(fmt = GFAWK_CFUNC_ARG(1)->data.str->str; *fmt != '\0'; fmt++) {
		if ((*fmt == '%') && (curr < argc)) {
			char ofmt[128];
			const char *start = fmt++;
			if ((*fmt == '-') || (*fmt == '+')) fmt++;
			while(isdigit(*fmt) || (*fmt == '.')) fmt++;

			if ((fmt - start + 1) < sizeof(ofmt)-1) {
				memcpy(ofmt, start, (fmt - start + 1));
				ofmt[fmt - start + 1] = '\0';
				ac = GFAWK_CFUNC_ARG(curr);
				switch(*fmt) {
					case 's':
						if (gfawk_cast_to_str(ctx, ac) == 0)
							fprintf(f, ofmt, ac->data.str->str);
						break;
					case 'd':
						if (gfawk_cast_to_num(ctx, ac) == 0)
							fprintf(f, ofmt, (int)ac->data.num);
						break;
					case 'f':
						if (gfawk_cast_to_num(ctx, ac) == 0)
							fprintf(f, ofmt, (double)ac->data.num);
						break;
					default:
						fprintf(f, "<invalid format %s>", ofmt);
				}
			}
			else
				fprintf(f, "<format too long>");
			curr++;
		}
		else
			fputc(*fmt, f);
	}
}

GFAWK_API int gfawk_stdio_init(gfawk_ctx_t *ctx)
{
	gfawk_pkg_t *pkg;
	htpp_t *files;
	gfawk_cell_t *v;

	v = gfawk_symtab_regvar(ctx, "FEOF", GFAWK_SCALAR);
	v->type = GFAWK_STR; v->data.str = gfawk_str_new_from_literal(ctx, "\n<FEOF>\n", -1);
	if (v->data.str == NULL) return -1;

	pkg = gfawk_calloc(ctx, sizeof(gfawk_pkg_t), 1);
	if (pkg == NULL) return -1;
	pkg->next = ctx->pkg_head;
	ctx->pkg_head = pkg;
	pkg->uninit_cb = stdio_uninit_cb;
	pkg->data[1].ptr = v;
	htpp_init(pkg->data[0].ptr = files = gfawk_malloc(ctx, sizeof(htpp_t)), strhash, strkeyeq);
	if (files == NULL) {
		free(pkg);
		return -1;
	}

	gfawk_symtab_regcfunc(ctx, "fgetline",  gfawk_fgetline);
	gfawk_symtab_regcfunc(ctx, "fclose",    gfawk_fclose);
	gfawk_symtab_regcfunc(ctx, "fprintf",   gfawk_fprintf);

	return 0;
}
