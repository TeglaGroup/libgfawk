typedef double gfawk_num_t;
typedef long gfawk_refco_t;
#define GFAWK_API
#include <glib.h>
#define gfawk_malloc(ctx, size) g_malloc(size)
#define gfawk_calloc(ctx, n, m) g_calloc(n, m)
#define gfawk_realloc(ctx, ptr, size) g_realloc(ptr, size)
#define gfawk_free(ctx, ptr) g_free(ptr)

#include <math.h>
#define gfawk_strtod(str) g_strtod(str, NULL)
#define gfawk_fmod(x, y) fmod(x, y)
#define GFAWK_NUM_PRINTF_FMT "%g"
