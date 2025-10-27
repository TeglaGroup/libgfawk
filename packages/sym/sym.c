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

#include "libgfawk.h"
#include "execute.h"
#include "symtab.h"

static void gfawk_sym_get_ref(gfawk_ctx_t *ctx, const char *fname, int argc, gfawk_cell_t *retval)
{
	gfawk_cell_t *s;

	if ((argc != 1) || (GFAWK_CFUNC_ARG(0)->type != GFAWK_STR))
		return;

	s = gfawk_sym_lookup(ctx, GFAWK_CFUNC_ARG(0)->data.str->str);
	if (s == NULL)
		return;

	if (s->type != GFAWK_SYMREF) {
		retval->type = GFAWK_SYMREF;
		retval->data.symref.is_local = 0;
		retval->data.symref.ref.global = s;
	}
	else
		*retval = *s;
}

static void gfawk_sym_get(gfawk_ctx_t *ctx, const char *fname, int argc, gfawk_cell_t *retval)
{
	gfawk_cell_t *s;

	if ((argc != 1) || (GFAWK_CFUNC_ARG(0)->type != GFAWK_STR))
		return;

	s = gfawk_sym_lookup(ctx, GFAWK_CFUNC_ARG(0)->data.str->str);
	if (s == NULL)
		return;

	if (s->type == GFAWK_STR) s->data.str->refco++;
	else if (s->type == GFAWK_ARRAY) s->data.arr->refco++;
	*retval = *s;
}


GFAWK_API int gfawk_sym_init(gfawk_ctx_t *ctx)
{
	gfawk_pkg_t *pkg;

	pkg = gfawk_calloc(ctx, sizeof(gfawk_pkg_t), 1);
	if (pkg == NULL) return -1;
	pkg->next = ctx->pkg_head;
	ctx->pkg_head = pkg;

	gfawk_symtab_regcfunc(ctx, "sym_get_ref",  gfawk_sym_get_ref);
	gfawk_symtab_regcfunc(ctx, "sym_get",  gfawk_sym_get);

	return 0;
}
