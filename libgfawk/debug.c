/*
libgfawk - A function-only AWK dialect

Copyright (c) 2017..2019 Tibor 'Igor2' Palinkas. All rights reserved.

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
#include "execute.h"
#include <stdio.h>

GFAWK_API const char *gfawk_ins_name(gfawk_ins_t i)
{
	switch(i) {
		case GFAWKI_MAKE_SYMREF:     return "MAKE_SYMREF";
		case GFAWKI_PUSH_NUM:        return "PUSH_NUM";
		case GFAWKI_PUSH_STR:        return "PUSH_STR";
		case GFAWKI_PUSH_SYMVAL:     return "PUSH_SYMVAL";
		case GFAWKI_PUSH_TOPVAR:     return "PUSH_TOPVAR";
		case GFAWKI_PUSH_REL:        return "PUSH_REL";
		case GFAWKI_PUSH_NIL:        return "PUSH_NIL";
		case GFAWKI_POP:             return "POP";
		case GFAWKI_POPJZ:           return "POPJZ";
		case GFAWKI_POPJNZ:          return "POPJNZ";
		case GFAWKI_NEG:             return "NEG";
		case GFAWKI_NOT:             return "NOT";
		case GFAWKI_EQ:              return "EQ";
		case GFAWKI_NEQ:             return "NEQ";
		case GFAWKI_LTEQ:            return "LTEQ";
		case GFAWKI_GTEQ:            return "GTEQ";
		case GFAWKI_LT:              return "LT";
		case GFAWKI_GT:              return "GT";
		case GFAWKI_IN:              return "IN";
		case GFAWKI_ADD:             return "ADD";
		case GFAWKI_SUB:             return "SUB";
		case GFAWKI_MUL:             return "MUL";
		case GFAWKI_DIV:             return "DIV";
		case GFAWKI_MOD:             return "MOD";
		case GFAWKI_CONCAT:          return "CONCAT";
		case GFAWKI_FORIN_FIRST:     return "FORIN_FIRST";
		case GFAWKI_FORIN_NEXT:      return "FORIN_NEXT";
		case GFAWKI_INCDEC:          return "INCDEC";
		case GFAWKI_SET:             return "SET";
		case GFAWKI_CALL:            return "CALL";
		case GFAWKI_RET:             return "RET";
		case GFAWKI_JMP:             return "JMP";
		case GFAWKI_ABORT:           return "ABORT";
	}
	return "<unknown instruction>";
}

GFAWK_API void gfawk_dump_symref(gfawk_symref_t *sr, int follow)
{
	if (sr->is_local)
		printf("{local at sp=%d}", sr->ref.local);
	else
		printf("{global %s (%p)}", sr->ref.global->name, (void *)sr->ref.global);
}


GFAWK_API void gfawk_dump(gfawk_ctx_t *ctx)
{
	size_t n;
	for(n = 0; n < ctx->code.used; n++) {
		gfawk_code_t *i = &ctx->code.code[n];
		printf("[%04ld %03d]  ", (long)n, i->line);
		switch(i->type) {
			case GFAWKC_INS:    printf("INS  %s", gfawk_ins_name(i->data.ins)); break;
			case GFAWKC_SYMREF: printf("SYMREF "); gfawk_dump_symref(i->data.symref, 0); break;
			case GFAWKC_NUM:    printf("NUM  "GFAWK_NUM_PRINTF_FMT, i->data.num); break;
			case GFAWKC_STR:    printf("STR  '%s' (ref=%ld, len=%ld/%ld)", i->data.str->str, (long)i->data.str->refco, (long)i->data.str->used, (long)i->data.str->alloced); break;
			case GFAWKC_CSTR:   printf("CSTR '%s'", i->data.cstr); break;
		}
		printf("\n");
	}
}

GFAWK_API void gfawk_dump_stack(gfawk_ctx_t *ctx)
{
	size_t n = ctx->sp;
	for(;;) {
		printf("[%ld] ", (long)n);
		gfawk_dump_cell(gfawk_peek(ctx, n), 1);
		printf("\n");
		if (n == 0)
			break;
		n--;
	}
	fflush(stdout);
}

