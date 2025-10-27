static void bas_end_main(gfawk_ctx_t *ctx)
{
	/* BASIC will always return main() with NIL */
	gfawkc_addi(ctx, GFAWKI_PUSH_NIL);
	gfawkc_addi(ctx, GFAWKI_RET);
	gfawkc_addnum(ctx, 1); /* main() always has 1 parameter */
	ctx->fp = 0;
}
