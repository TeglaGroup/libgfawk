/* Remember the IP for a label */
static void bas_add_label(gfawk_ctx_t *ctx, char *lab, double lineno)
{
	char tmp[128];

	if (lab == NULL) sprintf(lab = tmp, "%ld", (long)lineno);
	if (htpp_has(ctx->compiler.labels, lab)) libgfawk_error(ctx, "Ignoring duplicate label", ctx->parser.isp->fn, ctx->parser.isp->line+1, ctx->parser.isp->col+1);
	else htpp_set(ctx->compiler.labels, gfawk_strdup(ctx, lab), (void *)((long)ctx->code.used+1));
}

static void bas_add_jump(gfawk_ctx_t *ctx, char *lab, double lineno)
{
	char tmp[128];
	void *ip;

	if (lab == NULL) sprintf(lab = tmp, "%ld", (long)lineno);

	gfawkc_addi(ctx, GFAWKI_JMP);
	ip = (void *)ctx->code.used; htpp_set(ctx->compiler.lablink, ip, (void *)gfawk_strdup(ctx, lab));
	gfawkc_addnum(ctx, 7771);
}

static int bas_init_labels(gfawk_ctx_t *ctx)
{
	ctx->compiler.labels = gfawk_malloc(ctx, sizeof(htpp_t));
	if (ctx->compiler.labels == NULL) return -1;
	ctx->compiler.lablink = gfawk_malloc(ctx, sizeof(htpp_t));
	if (ctx->compiler.lablink == NULL) {gfawk_free(ctx, ctx->compiler.labels); ctx->compiler.labels = NULL; return -1; }
	htpp_init(ctx->compiler.labels, (unsigned int (*)(const void *))strhash_case, (int (*)(const void *, const void *))strkeyeq_case);
	htpp_init(ctx->compiler.lablink, ptrhash, ptrkeyeq);
	return 0;
}

static int bas_uninit_labels(gfawk_ctx_t *ctx)
{
	htpp_entry_t *e;

	for(e = htpp_first(ctx->compiler.lablink); e != NULL; e = htpp_next(ctx->compiler.lablink, e)) {
		void *addr = htpp_get(ctx->compiler.labels, e->value);
		if (addr == NULL) { libgfawk_error(ctx, "Undefined goto label:", ctx->parser.isp->fn, ctx->parser.isp->line+1, ctx->parser.isp->col+1); libgfawk_error(ctx, e->value, ctx->parser.isp->fn, ctx->parser.isp->line+1, ctx->parser.isp->col+1); return -1; }
		ctx->code.code[(long)e->key].data.num = (long)addr-1;
		gfawk_free(ctx, e->value);
	}

	for(e = htpp_first(ctx->compiler.labels); e != NULL; e = htpp_next(ctx->compiler.labels, e))
		free(e->key);
	htpp_uninit(ctx->compiler.labels);
	htpp_uninit(ctx->compiler.lablink);
	gfawk_free(ctx, ctx->compiler.labels); ctx->compiler.labels = NULL;
	gfawk_free(ctx, ctx->compiler.lablink); ctx->compiler.lablink = NULL;
	return 0;
}
