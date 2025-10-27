/* Internal: langauge parsers use this file to create the bytecode.
   Host applications won't need any of these */

GFAWK_API void gfawkc_addi(gfawk_ctx_t *ctx, gfawk_ins_t ins);
GFAWK_API void gfawkc_addnum(gfawk_ctx_t *ctx, gfawk_num_t num);
GFAWK_API void gfawkc_addcs(gfawk_ctx_t *ctx, const char *s);
GFAWK_API void gfawkc_adds(gfawk_ctx_t *ctx, const char *s);
GFAWK_API int gfawkc_addsymref(gfawk_ctx_t *ctx, const char *name, int isarr, int stack_from);

#include <libgfawk/execute.h>

#define GFAWK_PUSH_IP() gfawk_push_num(ctx, ctx->code.used)
#define GFAWK_CURR_IP() ctx->code.used

static void lazy_binop1(gfawk_ctx_t *ctx, int is_or) { gfawkc_addi(ctx, is_or ? GFAWKI_POPJNZ : GFAWKI_POPJZ); GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 777); }

static void lazy_binop2(gfawk_ctx_t *ctx, int is_or)
{
	size_t jmp1 = gfawk_pop_num(ctx, 1);

	/* if second operand is true (and:false), jump to emit true (and:false) */
	gfawkc_addi(ctx, is_or ? GFAWKI_POPJNZ : GFAWKI_POPJZ);
	gfawkc_addnum(ctx, GFAWK_CURR_IP()+5);

	/* push false and skip true (and: false) */
	gfawkc_addi(ctx, GFAWKI_PUSH_NUM);
	gfawkc_addnum(ctx, is_or ? 0 : 1);
	gfawkc_addi(ctx, GFAWKI_JMP);
	gfawkc_addnum(ctx, GFAWK_CURR_IP()+3);

	/* emit true (and: false) */
	ctx->code.code[jmp1].data.num = GFAWK_CURR_IP();
	gfawkc_addi(ctx, GFAWKI_PUSH_NUM);
	gfawkc_addnum(ctx, is_or ? 1 : 0);
}

