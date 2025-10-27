#include <stdio.h>
#include <libgfawk/strcasecmp_hack.h>

/* Glue: the host application implements this to report errors from the parser
   or execution */
GFAWK_API void libgfawk_error(gfawk_ctx_t *ctx, const char *str, const char *loc_fn, long loc_line, long loc_col);

/* Common case shorthand for returning a value as well */
#define LIBGFAWK_ERROR(ctx, str, loc_fn, loc_line, loc_col, retval) \
	do { libgfawk_error(ctx, str, loc_fn, loc_line, loc_col); return retval; } while(0)

/*** The rest of this file contains internal API for parsers ***/

GFAWK_API void gfawk_errbuff(gfawk_ctx_t *ctx, size_t len);
GFAWK_API void gfawk_close_include(gfawk_ctx_t *ctx, gfawk_src_t *src);

/* GFAWKI_INCDEC parameter bits */
#define GFAWK_INCDEC_INC 1
#define GFAWK_INCDEC_POST 2

#define GFAWK_ERR ctx->errbuff
#define GFAWK_ERROR(ctx, len, fmt) \
do { \
	gfawk_errbuff(ctx, len); \
	if (ctx->errbuff != NULL) { sprintf fmt; libgfawk_error(ctx, ctx->errbuff, "<runtime>", ctx->code.code[ctx->ip].line, 0); } \
	ctx->exec.error = 1; \
} while(0)

/* common code for jumping back from the end of a pre-test loop */
#define loop_pretest_jumpback() \
			size_t skip, back; \
			skip = gfawk_pop_num(ctx, 1); \
			back = gfawk_pop_num(ctx, 1); \
			gfawkc_addi(ctx, GFAWKI_JMP); \
			gfawkc_addnum(ctx, back); \
			ctx->code.code[skip].data.num = GFAWK_CURR_IP();

/* need to fetch SUBSEP on the fly */
#define parse_aix_expr() \
			gfawkc_addi(ctx, GFAWKI_MAKE_SYMREF); \
			gfawkc_addsymref(ctx, "SUBSEP", ctx->compiler.numidx, 0); \
			gfawkc_addnum(ctx, 0); \
			gfawkc_addi(ctx, GFAWKI_PUSH_SYMVAL); \
			gfawkc_addi(ctx, GFAWKI_CONCAT);

#define gfawk_parser_loop(yyctxtype, STYPE, lex, parse, ctx, next, done) \
	yyctxtype yyctx; \
	int res; \
	parse ## _init(&yyctx); \
	for(;;) { \
		STYPE lval; \
		res = parse(&yyctx, ctx, lex(&lval, ctx), &lval); \
		if (res != next) break; \
	} \
	return res != done;
