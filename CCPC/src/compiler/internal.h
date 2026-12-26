#ifndef CCPC_INTERNAL_H
#define CCPC_INTERNAL_H

#include "ccpc.h"
#include <setjmp.h>

typedef struct ccpc_arena ccpc_arena;

typedef struct {
    ccpc_unit *u;
    ccpc_arena *arena;
    ccpc_diag **last_diag;
    int line;
    jmp_buf oom;
} ccpc_ctx;

/* table.c */
int ccpc_upper(int c);
int ccpc_index(ccpc_str s, const char *word);       /* Instr sans casse, -1 si absent */
int ccpc_index_exact(ccpc_str s, const char *word); /* Instr avec casse */
int ccpc_rindex(ccpc_str s, char c);
int ccpc_lindex(ccpc_str s, char c);
ccpc_str ccpc_sub(ccpc_str s, int from, int to);    /* [from, to[ borne */
ccpc_str ccpc_trim(ccpc_str s);                     /* espaces, tabulations, CR, LF */
ccpc_str ccpc_ltrim(ccpc_str s);

/* arena.c */
ccpc_arena *ccpc_arena_new(void);
void ccpc_arena_free(ccpc_arena *a);
void *ccpc_alloc(ccpc_ctx *c, size_t n);            /* mis a zero, ne renvoie pas NULL */

/* lex.c */
typedef struct {
    ccpc_str text;          /* ligne sans drapeaux */
    unsigned flags;
    int call;               /* position de /F: a executer, -1 sinon */
    int calc;               /* position de /C(, -1 sinon */
} ccpc_lexed;

void ccpc_split_lines(ccpc_ctx *c, ccpc_str buf);
ccpc_lexed ccpc_lex_line(ccpc_str line);
/* Gabarit de la portion [from, to[ de la ligne */
ccpc_tpl ccpc_template(ccpc_ctx *c, const ccpc_lexed *l, int from, int to);
int ccpc_has_dynamic(const ccpc_tpl *t);

void ccpc_report(ccpc_ctx *c, int line, int error, const char *fmt, ...);
#endif
