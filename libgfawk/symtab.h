/* Register a C function so the script can call it */
GFAWK_API int gfawk_symtab_regcfunc(gfawk_ctx_t *ctx, const char *name, gfawk_cfunc_t cfunc);

/* Register a global variable; tclass is either GFAWK_SCALAR or GFAWK_ARRAY;
   when array, the array initialization is done and the cell is an empty
   array; when scalar, the cell is initialized to NIL */
GFAWK_API gfawk_cell_t *gfawk_symtab_regvar(gfawk_ctx_t *ctx, const char *name, gfawk_celltype_t tclass);

/* Return the cell of a global variable by name or NULL if it doesn't exist */
GFAWK_API gfawk_cell_t *gfawk_sym_lookup(gfawk_ctx_t *ctx, const char *name);


/* Return the actual data cell of a symref; if the symref is an array, this
   is the cell within the array at the specific index. If arr_create is
   non-zero, array elements indexed are created. If parent is not NULL
   it is loaded with the innermost array hosting the cell (or NULL for vars).
   Note: it is really implemented in execute.c for inlining/performance */
GFAWK_API gfawk_cell_t *gfawk_symtab_deref(gfawk_ctx_t *ctx, const gfawk_symref_t *sr, int arr_create, gfawk_cell_t **parent);

/* Internal: register a new script function while parsing */
GFAWK_API int gfawk_symtab_regfunc(gfawk_ctx_t *ctx, const char *name, size_t addr, int numargs, int numfixedargs);
