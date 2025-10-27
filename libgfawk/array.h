#include <libgfawk/libgfawk.h>

/* Create an empty array in dst */
GFAWK_API void gfawk_array_init(gfawk_ctx_t *ctx, gfawk_cell_t *dst);

/* Destroy the array in dst: free all indices and values */
GFAWK_API void gfawk_array_free(gfawk_ctx_t *ctx, gfawk_cell_t *dst);

/* Allocate and build a list of all indices of an array, load out_len
   with the size of the list */
GFAWK_API gfawk_arridx_t *gfawk_array_dump_list(gfawk_ctx_t *ctx, gfawk_cell_t *arrcell, size_t *out_len);

/* Convenience call for C applications to retrieve an array member; the
   vararg part is a list of gfawk_celltype_t and index pairs, terminated
   by a GFAWK_NIL. Non-existent index is created if create is non-zero.
   Returns NULL if create==0 and the index does not exist.
   For example:

   gfawk_array_resolve_c(ctx, 1, arr, GFAWK_NUM, (gfawk_num_t)(n-offs), GFAWK_NIL);
*/
GFAWK_API gfawk_cell_t *gfawk_array_resolve_c(gfawk_ctx_t *ctx, int create, gfawk_cell_t *arrcell, ...);
