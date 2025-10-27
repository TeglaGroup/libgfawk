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

#ifndef LIBGFAWK_DATA_H
#define LIBGFAWK_DATA_H

#define GFAWK_API_VER 4

#include <stddef.h>
#include <libgfawk/config.h>
#include <glib.h>

typedef struct gfawk_cell_s gfawk_cell_t;
typedef struct gfawk_ctx_s gfawk_ctx_t;

typedef enum {
	GFAWK_NIL,
	GFAWK_NUM,
	GFAWK_STR,
	GFAWK_STRNUM,
	GFAWK_ARRAY,
	GFAWK_FUNC,
	GFAWK_SYMREF,   /* symtab reference: reference by name */

	/* marker for returning from a C call */
	GFAWK_CCALL_RET,

	/* classes for symtab: GFAWK_SCALAR, GFAWK_ARRAY, GFAWK_FUNC */
	GFAWK_SCALAR = GFAWK_NIL
} gfawk_celltype_t;

typedef struct {
	gfawk_num_t num; /* for strnum this is the string converted to number (cache) */
	gfawk_refco_t refco;
	size_t used, alloced; /* not including the \0 (allocation is +1 in size) */
	char str[1]; /* extends beyond the srtuct */
} gfawk_str_t;

typedef struct {
	gfawk_celltype_t type; /* GFAWK_NUM, GFAWK_STRNUM or GFAWK_STR */
	union {
		gfawk_num_t num;
		gfawk_str_t *str;
	} data;
} gfawk_arridx_t;

typedef struct {
	gfawk_refco_t refco;
	long uid;
	GHashTable *hash;  /* gfawk_arridx_t -> value-cell hash */
	unsigned destroying:1;
} gfawk_arr_t;

/* Script callable functions implemnented in C shall have this prototype: */
typedef void (*gfawk_cfunc_t)(gfawk_ctx_t *ctx, const char *fname, int argc, gfawk_cell_t *retval);

/* A function implemented in script */
typedef struct {
	const char *name; /* points to a cell name */
	gfawk_cfunc_t cfunc;
	size_t ip;
	int numargs, numfixedargs;
} gfawk_func_t;

/* A named symbol (variable) */
typedef struct {
	union {
		gfawk_cell_t *global; /* points to a symtab entry */
		int local;           /* relative sp to a local var; fp+local is the absolute address on the stack */
	} ref;
	char is_local; /* selects addr.sp over addr.global */
	size_t idx_len; /* length of idx; 0 for scalar; has to be size_t because this type is used for for(in) index lists */
	gfawk_arridx_t *idx;
} gfawk_symref_t;

struct gfawk_cell_s {
	char *name;  /* points to the hash key if global */
	gfawk_celltype_t type;
	union {
		gfawk_num_t num;  /* pure number */
		gfawk_str_t *str; /* string or strnum */
		gfawk_arr_t *arr; /* an array of cells */
		gfawk_symref_t symref;
		gfawk_func_t func;
	} data;
};

typedef enum {
	GFAWKI_MAKE_SYMREF, /* take entries from the stack and replace with a symref cell */
	GFAWKI_PUSH_NUM,
	GFAWKI_PUSH_STR,
	GFAWKI_PUSH_SYMVAL, /* take a symref from the top of the stack and replace it with the sym value; same as topvar but removes the var ref from stack */
	GFAWKI_PUSH_TOPVAR, /* deref the var on stack-top and push its value without removing the symref; same as symval but doesn't remove the var ref from stack */
	GFAWKI_PUSH_REL,    /* take a previous stack element, relatively addressed from current sp (-1 means top) and copy-push it on top */
	GFAWKI_PUSH_NIL,
	GFAWKI_POP,
	GFAWKI_POPJZ,
	GFAWKI_POPJNZ,
	GFAWKI_NEG,
	GFAWKI_NOT,
	GFAWKI_EQ,
	GFAWKI_NEQ,
	GFAWKI_LTEQ,
	GFAWKI_GTEQ,
	GFAWKI_LT,
	GFAWKI_GT,
	GFAWKI_IN,
	GFAWKI_ADD,
	GFAWKI_SUB,
	GFAWKI_MUL,
	GFAWKI_DIV,
	GFAWKI_MOD,
	GFAWKI_CONCAT,
	GFAWKI_FORIN_FIRST,
	GFAWKI_FORIN_NEXT,
	GFAWKI_INCDEC,
	GFAWKI_SET,
	GFAWKI_CALL,
	GFAWKI_RET,
	GFAWKI_JMP,
	GFAWKI_ABORT
} gfawk_ins_t;

/* the bytecode is built of gfawk_code_t entries */
typedef struct {
	enum {
		GFAWKC_INS,
		GFAWKC_SYMREF,
		GFAWKC_NUM,
		GFAWKC_STR,
		GFAWKC_CSTR  /* constant string - do not free */
	} type;
	union {
		gfawk_ins_t ins;
		gfawk_symref_t *symref;
		gfawk_num_t num;
		gfawk_str_t *str;  /* string literal allocated during compilation */
		const char *cstr; /* constant string literal stored during compilation */
	} data;
	unsigned int line;
} gfawk_code_t;

/* Number of cells on each stack page allocated */
#define GFAWK_STACK_PAGE_SIZE 256

/* Maximum depth of #includes */
#define GFAWK_MAX_INCLUDE_STACK 16

/* Parsers keep track of source files using: */
typedef struct gfawk_src_s {
	char *fn;                   /* upon include, filled in by libgfawk; gfawk_free()'d on EOF */
	long line, col, last_col;  /* line and column number within the file being parsed, both counting from 0; last_col is the max col in the previous line */
	void *user_data;           /* filed in by the application */
} gfawk_src_t;

typedef struct gfawk_pkg_s {
	union { long l; gfawk_num_t num; void *ptr; } data[8];
	void (*str_free_cb)(struct gfawk_pkg_s *pkg, gfawk_ctx_t *ctx, gfawk_str_t *str); /* called once for an str when the refco of the string dropped to zero, before the final string free */
	void (*uninit_cb)(struct gfawk_pkg_s *pkg, gfawk_ctx_t *ctx); /* called when the ctx is uninited */
	struct gfawk_pkg_s *next;
} gfawk_pkg_t;

/* call func on all package in ctx */
#define GFAWK_PKG_CALL(ctx, func, args) { gfawk_pkg_t *p, *next; for(p = ctx->pkg_head; p != NULL; p = next) { next = p->next; if (func != NULL) func args; } }

struct gfawk_ctx_s {
	htsp_t symtab;     /* global symbols: name->cell */

	struct {
		int (*get_char)(gfawk_ctx_t *ctx, gfawk_src_t *src); /* caller defined */
		int (*include)(gfawk_ctx_t *ctx, gfawk_src_t *src, int opening, gfawk_src_t *from); /* optional: caller defined for #include support; if opening is zero, close the file; if opening is non-zero, 'from' is the current file that is executing the include */
		gfawk_src_t *isp; /* include stack pointer: current file being loaded */
		gfawk_src_t include_stack[GFAWK_MAX_INCLUDE_STACK];
		int in_textblk, pushback; /* text block escape char and one character can be pushed back */
		char *buff, *curr_func;
		size_t used, alloced;
		unsigned textblk_state, in_eof:1;        /* in_eof: got EOF on the current level of include already */
	} parser;

	struct {
		int alloced, used;  /* number of pages allocated or in use */
		int avail;          /* available items on the current page */
		gfawk_cell_t **page; /* pointer to each page */
	} stack;

	struct {
		size_t used, alloced;
		gfawk_code_t *code;
	} code;

	struct {
		int numargs, numfixedargs, numidx, funcdef_offs; /* number of function arguments and array indices during parsing; BASIC: stack offset where local variables start */
		GHashTable * *labels, *lablink; /* for BASIC: label->ip, ip->label backref */
	} compiler;

	size_t errbuff_alloced;
	char *errbuff;

	/* execution */
	size_t ip;          /* instruction pointer: next instruction to process */
	size_t sp, fp;      /* sp: stack pointer: next (yet unused) item to write; fp: frame pointer on the stack */

	long arr_uid;

	struct {
		unsigned trace:1;
		unsigned error:1;
	} exec;

	gfawk_pkg_t *pkg_head;  /* singly linked list of addon packages */
	void *user_data;       /* user_data: filled in and used by the host app and optional package data */
};

typedef enum {
	GFAWK_ER_FIN,        /* success: function call finished; caller MUST pop the result from the stack */
	GFAWK_ER_STEPS,      /* ran out of steps; more execute() is needed */
	GFAWK_ER_ERROR       /* runtime error: the stack is in invalid state, reset required */
} gfawk_execret_t;


/* invalid stack address */
#define GFAWK_STACK_INVALID (-1)

/* invalid code address */
#define GFAWK_CODE_INVALID (-1)

/* Initialize an empty script context ctx (allocated by the caller) */
GFAWK_API void gfawk_init(gfawk_ctx_t *ctx);

/* Free all resources (stack, VM, symbols) and leave ctx empty; ctx
   itself is not free'd as it's allocated by the caller */
GFAWK_API void gfawk_uninit(gfawk_ctx_t *ctx);

/* portable version of the standard strdup() function (whcih is not C89),
   using context-specific memory allocation */
GFAWK_API char *gfawk_strdup(gfawk_ctx_t *ctx, const char *s);

/* Debug: print a cell to stdout; if verbose is 1, also print metadata */
GFAWK_API void gfawk_dump_cell(gfawk_cell_t *cell, int verbose);

#endif /* LIBGFAWK_DATA_H */
