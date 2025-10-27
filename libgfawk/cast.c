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
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "str.h"
#include "execute.h"
#include "parser.h"

GFAWK_API int gfawk_cast_to_num(gfawk_ctx_t *ctx, gfawk_cell_t *cell)
{
	gfawk_num_t res;

	switch(cell->type) {
		case GFAWK_NUM: return 0;
		case GFAWK_STRNUM:
			res = cell->data.str->num;
			break;
		case GFAWK_STR:
			res = gfawk_strtod(cell->data.str->str);
			break;
		case GFAWK_FUNC:
			res = cell->data.func.ip;
			break;
		case GFAWK_ARRAY:
			res = cell->data.arr->uid;
			break;
		case GFAWK_SYMREF:
		case GFAWK_CCALL_RET:
			GFAWK_ERROR(ctx, 32, (GFAWK_ERR, "cast-to-num: invalid type\n"));
			return -1;
		case GFAWK_NIL:
			res = 0;
			break;
	}

	gfawk_cell_free(ctx, cell);
	cell->type = GFAWK_NUM;
	cell->data.num = res;

	return 0;
}

GFAWK_API int gfawk_cast_to_str(gfawk_ctx_t *ctx, gfawk_cell_t *cell)
{
	char buff[128];
	const char *res;
	gfawk_num_t n;

	switch(cell->type) {
		case GFAWK_NUM:
			sprintf(buff, GFAWK_NUM_PRINTF_FMT, cell->data.num);
			n = cell->data.num;
			cell->data.str = gfawk_str_new_from_literal(ctx, buff, -1);
			cell->data.str->num = n;
			cell->type = (cell->data.str == NULL) ? GFAWK_NIL : GFAWK_STRNUM; /* special case: we know the numeric value */
			return 0;
		case GFAWK_STRNUM:
		case GFAWK_STR:
			return 0;
		case GFAWK_FUNC:
			res = cell->data.func.name;
			break;
		case GFAWK_SYMREF:
		case GFAWK_ARRAY:
		case GFAWK_CCALL_RET:
			GFAWK_ERROR(ctx, 32, (GFAWK_ERR, "cast-to-str: invalid type\n"));
			return -1;
		case GFAWK_NIL:
			res = "";
			break;
	}

	/* no need to free cell as it was scalar */
	cell->data.str = gfawk_str_new_from_literal(ctx, res, -1);
	cell->type = (cell->data.str == NULL) ? GFAWK_NIL : GFAWK_STR;
	return 0;
}
