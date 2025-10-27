/*
libgfawk - A function-only AWK dialect

Copyright (c) 2017..2020 Tibor 'Igor2' Palinkas. All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:

  * 1. Redistributions of source code must retain the above copyright notice,
    this list of conditions and the following disclaimer.
  * 2. Redistributions in binary form must reproduce the above copyright
    notice, this list of conditions and the following disclaimer in the
    documentation and/or other materials provided with the distribution.
  * 3. Neither the name of the copyright holder nor the names of its
    contributors may be used to endorse or promote products derived from this
    software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

Project page: http://repo.hu/projects/libgfawk
Source code: svn://repo.hu/libgfawk/trunk
Contact the author: http://igor2.repo.hu/contact.html
*/

#include "libgfawk.h"
#include "parser.h"
#include "gfawk.y.tab.h"
#include "lexer_inlines.h"

GFAWK_API int gfawk_lex_gfawk(gfawk_STYPE *lval, gfawk_ctx_t *ctx)
{
	int chr, nchr;
	char tmp[128];

	restart:;

	if (ctx->parser.in_eof) goto handle_eof;
	lex_textblk_exec(T_STRING, goto restart, '\n');

	/* token start, leading whitespace already removed */

	ctx->parser.used = 0;

	if (isalpha(chr) || (chr == '_')) { /* read an id or keyword */
		append(chr, return -1);
		for(;;) {
			chr = getch(ctx);
			if (!(isalpha(chr)) && !(isdigit(chr)) && (chr != '_')) {
				ungetch(ctx, chr);
				break;
			}
			append(chr, return -1);
		}
		append('\0', return -1); /* append a virtual \0 so it's easier to strcmp */
		if      (strcmp(ctx->parser.buff, "function") == 0)        return T_FUNCTION;
		else if (strcmp(ctx->parser.buff, "for") == 0)             return T_FOR;
		else if (strcmp(ctx->parser.buff, "do") == 0)              return T_DO;
		else if (strcmp(ctx->parser.buff, "while") == 0)           return T_WHILE;
		else if (strcmp(ctx->parser.buff, "if") == 0)              return T_IF;
		else if (strcmp(ctx->parser.buff, "else") == 0)            return T_ELSE;
		else if (strcmp(ctx->parser.buff, "in") == 0)              return T_IN;
		else if (strcmp(ctx->parser.buff, "return") == 0)          return T_RETURN;
		else if (strcmp(ctx->parser.buff, "include") == 0)         { lex_include(goto restart); }
		else {
			lval->str = gfawk_strdup(ctx, ctx->parser.buff);
			return (lval->str == NULL) ? -1 : T_ID;
		}
	}
	else if (isdigit(chr)) { /* read a number */
		append(chr, return -1);
		if (chr == '0') {
			nchr = getch(ctx);
			if (nchr == 'x') {
				gfawk_readup(ctx, "0123456789abcdefABCDEF");
				lval->num = strtol(ctx->parser.buff, NULL, 16);
				return T_NUM;
			}
			ungetch(ctx, nchr);
		}
		return read_numeric(ctx, &lval->num, 0, T_NUM);
	}
	else switch(chr) {
		case '@': case '?': case ':': case '(': case ')':
		case '\\': case ']': case ',': case '{': case '}':
			return chr;

		case '[': { lex_textblk_start(goto restart); }

		case '.':
			nchr = getch(ctx);
			if (!isdigit(nchr)) {
				ungetch(ctx, nchr);
				return '.';
			}
			else {
				append('.', return -1); append(nchr, return -1);
				return read_numeric(ctx, &lval->num, 1, T_NUM);
			}
			break;
		case '+':
			nchr = getch(ctx); append(chr, return -1);
			switch(nchr) {
				case '+': return T_PP;
				case '=': return T_PLEQ;
				default: ungetch(ctx, nchr); return chr;
			}
			break;

		case '-':
			nchr = getch(ctx); append(chr, return -1);
			switch(nchr) {
				case '-': return T_MM;
				case '=': return T_MIEQ;
				default: ungetch(ctx, nchr); return chr;
			}
			break;

		case_op_ch2('/', '=', T_DIEQ);
		case_op_ch2('*', '=', T_MUEQ);
		case_op_ch2('%', '=', T_MOEQ);
		case_op_ch2('=', '=', T_EQ);
		case_op_ch2('!', '=', T_NEQ);
		case_op_ch2('<', '=', T_LTEQ);
		case_op_ch2('>', '=', T_GTEQ);
		case_op_ch2('&', '&', T_AND);
		case_op_ch2('|', '|', T_OR);

		case ';': /* separator: starts with a ';', then contains a sequence of whitespace and ; */
			return ';';

		case '#': /* comment, up to the end of line */
			readtil(ctx, "\n\r");
			gfawk_readup(ctx, " \t\r\n");
			goto restart;

		case '\"': 
			if (read_strlit(ctx, '\"') == 0) return T_NIL;
			lval->str = gfawk_strdup(ctx, ctx->parser.buff);
			return (lval->str == NULL) ? -1 : T_STRING;

		case EOF:   { lex_got_eof(goto restart); }

		default:
			sprintf(tmp, "Invalid character on input: '%c'\n", chr);
			LIBGFAWK_ERROR(ctx, tmp, ctx->parser.isp->fn, ctx->parser.isp->line+1, ctx->parser.isp->col+1,  -1);
	}
}
