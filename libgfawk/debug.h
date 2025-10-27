/* Return the name of an instruction of a bytecode */
GFAWK_API const char *gfawk_ins_name(gfawk_ins_t i);

/* Dump the bytecode of a context to stdout in human readable form */
GFAWK_API void gfawk_dump(gfawk_ctx_t *ctx);

/* Dump a symref to stdout in human readable form */
GFAWK_API void gfawk_dump_symref(gfawk_symref_t *sr, int follow);

/* Dump the stack of the context to stdout in human readable form */
GFAWK_API void gfawk_dump_stack(gfawk_ctx_t *ctx);


