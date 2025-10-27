/*
libgfawk - A function-only AWK dialect

Copyright (c) 2023 Tibor 'Igor2' Palinkas. All rights reserved.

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

/* Forceful script suspend/resume */

#include "libgfawk.h"
#include "execute.h"
#include "symtab.h"

#define GFAWK_ER_SUSPENDED (GFAWK_ER_ERROR+1)

#define gfawk_susp_flags ctx->stack.page[0][0].data.func.ip
#define gfawk_susp_steps ctx->stack.page[0][1].data.func.ip

enum gfawk_suspflg_e { /* INTERNAL: bitfield in GFAWK_SUSPIDX_FLAGS */
	GFAWK_SUSPFLG_YIELD = 1,
};

/* call this from your C function called from the gfawk script to suspend the
   gfawk script immediately after your C function returned to gfawk. */
GFAWK_API void gfawk_suspend(gfawk_ctx_t *ctx)
{
	/* make sure gfawk_resume() returns */
	gfawk_susp_flags |= GFAWK_SUSPFLG_YIELD;
}

/* Resume execution until preconfigured steps are reached or
   the script is suspended. Same as gfawk_execute(), plus some
   logics for handling suspension */
GFAWK_API gfawk_execret_t gfawk_resume(gfawk_ctx_t *ctx)
{
	gfawk_susp_flags &= ~GFAWK_SUSPFLG_YIELD;

	for(;gfawk_susp_steps > 0; gfawk_susp_steps--) {
		gfawk_execret_t res = gfawk_execute(ctx, 1);
/*printf("res=%d flags=%d\n", res, gfawk_susp_flags);*/
		if (res != GFAWK_ER_STEPS)
			return res;
		if (gfawk_susp_flags & GFAWK_SUSPFLG_YIELD)
			return GFAWK_ER_SUSPENDED;
	}
	return GFAWK_ER_STEPS;
}

/* Same as gfawk_resume(), plus configures max number of steps to run. Overwrites
   any previous steps configuration. */
GFAWK_API gfawk_execret_t gfawk_execute_suspendable(gfawk_ctx_t *ctx, size_t steps)
{
	gfawk_susp_steps = steps;
	return gfawk_resume(ctx);
}

/* Set up suspend states on the bottom of the stack. Must be called on a ctx
   that is already initialized but has an empty stack; typically before
   the first function call is set up from C. */
GFAWK_API int gfawk_make_suspendable(gfawk_ctx_t *ctx)
{
	/* we are going to store states on the bottom of the stack so the stack needs to be empty */
	if (ctx->sp != 0)
		return -1;

	/* initialize states on the bottom of the stack */
	gfawk_push_alloc(ctx); gfawk_push_alloc(ctx); /* allocate two NILs */
	gfawk_susp_flags = 0;
	gfawk_susp_steps = 0;
	return 0;
}

/* gfawk function yield() that suspends the script from within the script */
static void gfawk_yield(gfawk_ctx_t *ctx, const char *fname, int argc, gfawk_cell_t *retval)
{
	gfawk_suspend(ctx);
}

/* package initialization; call this before parsing the script so that the
   script has access to yield() */
GFAWK_API int gfawk_suspend_init(gfawk_ctx_t *ctx)
{
	gfawk_pkg_t *pkg;

	pkg = gfawk_calloc(ctx, sizeof(gfawk_pkg_t), 1);
	if (pkg == NULL) return -1;
	pkg->next = ctx->pkg_head;
	ctx->pkg_head = pkg;

	gfawk_symtab_regcfunc(ctx, "yield",  gfawk_yield);

	return 0;
}
