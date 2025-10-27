#ifndef LIBGFAWK_EXECUTE_H
#define LIBGFAWK_EXECUTE_H

#include <libgfawk/libgfawk.h>

/* Allocate (and return) a new cell on top of the stack, initialized to NIL */
GFAWK_API gfawk_cell_t *gfawk_push_alloc(gfawk_ctx_t *ctx);

/* Push a number or string on the stack, return the stack addess */
GFAWK_API size_t gfawk_push_num(gfawk_ctx_t *ctx, gfawk_num_t num);
GFAWK_API size_t gfawk_push_str(gfawk_ctx_t *ctx, const char *str);

/* Remove the cell on top of the stack and copy it into dst. The caller
   needs to call gfawk_cell_free() on dst. */
GFAWK_API int gfawk_pop(gfawk_ctx_t *ctx, gfawk_cell_t *dst);

/* Return a pointer to a cell in the stack, without changing the stack.
   If addr is negative, it is relative to the stack top, -1 pointing to
   the top item of the stack; if addr is 0 or positive, it is addressing
   the stack from the bottom. */
GFAWK_API gfawk_cell_t *gfawk_peek(gfawk_ctx_t *ctx, int addr);


/* Pop a number from the stack; if expect_num is zero, convert to num as needed
   (else assert) */
GFAWK_API gfawk_num_t gfawk_pop_num(gfawk_ctx_t *ctx, int expect_num);

/* Release resources used by the cell and set cell to NIL */
GFAWK_API void gfawk_cell_free(gfawk_ctx_t *ctx, gfawk_cell_t *cell);

/* Copy src to dst, increasing reference counters of strings and arrays as needed */
GFAWK_API void gfawk_cell_cpy(gfawk_ctx_t *ctx, gfawk_cell_t *dst, const gfawk_cell_t *src);

/* Prepare a function call; returns 0 and modifies the stack on success.
   Error means funcname is not a function or does not exist. The caller
   needs to call gfawk_call2() after a succesful call (else the stack
   items remain) */
GFAWK_API int gfawk_call1(gfawk_ctx_t *ctx, const char *funcname);

/* Caller calls gfawk_call1() then pushes args then calls gfawk_call2() to
   set up VM states for executing the function. Returns 0 on succes.
   Error means argc was larger than the number of arguments the function
   takes (the stack is cleaned up in this case). The caller needs to call
   gfawk_execute() if no error happened, that will execute the function and
   clean up the stack */
GFAWK_API int gfawk_call2(gfawk_ctx_t *ctx, int argc);

/* Execute code as set up by gfawk_call2(). Execute at most steps instructions
(-1 practically means no limit) */
GFAWK_API gfawk_execret_t gfawk_execute(gfawk_ctx_t *ctx, size_t steps);

/* Reset the VM so the stack and execution context is empty and a function
   can be called. This is the way to recover after execution limit is reached
   in gfawk_execute(). */
GFAWK_API void gfawk_reset(gfawk_ctx_t *ctx);

/* Eval to the argnth argument within a cfunc callback */
#define GFAWK_CFUNC_ARG(argn) gfawk_peek(ctx, -(argc-(argn)))

#endif /* LIBGFAWK_EXECUTE_H */
