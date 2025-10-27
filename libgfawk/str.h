#ifndef LIBGFAWK_STR_H
#define LIBGFAWK_STR_H

#include <libgfawk/libgfawk.h>

/* Allocate a new string and copy s in it. If len_limit is -1, the whole
   string is copied, else at most len_limit bytes are copied. */
GFAWK_API gfawk_str_t *gfawk_str_new_from_literal(gfawk_ctx_t *ctx, const char *s, size_t len_limit);

/* Allocate a new string cloning an existing one, plus bump allocation size
   by enlarge bytes */
GFAWK_API gfawk_str_t *gfawk_str_clone(gfawk_ctx_t *ctx, gfawk_str_t *src, size_t enlarge);

/* Duplicate src and return the new pointer (in some rare cases this is a new
   string) */
GFAWK_API gfawk_str_t *gfawk_str_dup(gfawk_ctx_t *ctx, gfawk_str_t *src);

/* Release src: decrease the refco and free it if there are no more refs */
GFAWK_API void gfawk_str_free(gfawk_ctx_t *ctx, gfawk_str_t *src);

/* Allocate a new string with refco=1 in which s1 and s2 are concatenated. */
GFAWK_API gfawk_str_t *gfawk_str_concat(gfawk_ctx_t *ctx, gfawk_str_t *s1, gfawk_str_t *s2);

#endif /* LIBGFAWK_STR_H */
