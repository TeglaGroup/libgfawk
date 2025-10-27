#ifndef LIBGFAWK_CAST_H
#define LIBGFAWK_CAST_H

#include <libgfawk/libgfawk.h>

/* Convert a cell to a different type, in-place. The rules of conversion
   matches how a cast works in a gfawk script. */
GFAWK_API int gfawk_cast_to_num(gfawk_ctx_t *ctx, gfawk_cell_t *cell);
GFAWK_API int gfawk_cast_to_str(gfawk_ctx_t *ctx, gfawk_cell_t *cell);

#endif /* LIBGFAWK_CAST_H */
