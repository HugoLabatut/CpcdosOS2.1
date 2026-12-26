/* Mots-cles et recherches de sous-chaines (equivalents Instr/Trim FreeBASIC). */
#include "internal.h"
#include <string.h>

#define CMD(index, id, fr, en, form) { index, #id, fr, en, CCPC_F_##form },
static const ccpc_cmd table[] = {
#include "commands.def"
};
#undef CMD

/* UCASE FreeBASIC : ASCII seulement, comme les scripts CP437 le demandent */
int ccpc_upper(int c) { return c >= 'a' && c <= 'z' ? c - 32 : c; }

int ccpc_index(ccpc_str s, const char *word)
{
    /* Le premier caractere ecarte presque toutes les positions */
    int n = (int)strlen(word), first = ccpc_upper(word[0]), i, j;
    if (!n) return s.n < 0 ? -1 : 0;
    for (i = 0; i + n <= s.n; i++) {
        if (ccpc_upper(s.p[i]) != first) continue;
        for (j = 1; j < n && ccpc_upper(s.p[i + j]) == ccpc_upper(word[j]); j++) ;
        if (j == n) return i;
    }
    return -1;
}

int ccpc_index_exact(ccpc_str s, const char *word)
{
    int n = (int)strlen(word), i;
    for (i = 0; i + n <= s.n; i++)
        if (!memcmp(s.p + i, word, (size_t)n)) return i;
    return -1;
}

int ccpc_lindex(ccpc_str s, char c)
{
    int i;
    for (i = 0; i < s.n; i++) if (s.p[i] == c) return i;
    return -1;
}

int ccpc_rindex(ccpc_str s, char c)
{
    int i = s.n;
    while (i-- > 0) if (s.p[i] == c) return i;
    return -1;
}

ccpc_str ccpc_sub(ccpc_str s, int from, int to)
{
    ccpc_str r;
    if (from < 0) from = 0;
    if (to > s.n) to = s.n;
    if (from > s.n) from = s.n;
    r.p = s.p + from;
    r.n = to > from ? to - from : 0;
    return r;
}

static int blank(char c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; }

ccpc_str ccpc_ltrim(ccpc_str s)
{
    while (s.n && blank(s.p[0])) { s.p++; s.n--; }
    return s;
}

ccpc_str ccpc_trim(ccpc_str s)
{
    s = ccpc_ltrim(s);
    while (s.n && blank(s.p[s.n - 1])) s.n--;
    return s;
}

const ccpc_cmd *ccpc_find_cmd(ccpc_str word, int *len)
{
    size_t i;
    /* Tous les mots-cles contiennent '/' ou commencent par '.' */
    int slash = ccpc_lindex(word, '/') >= 0, dot = ccpc_lindex(word, '.') >= 0;
    for (i = 0; i < sizeof table / sizeof *table; i++) {
        const ccpc_cmd *c = &table[i];
        if (!(c->form == CCPC_F_PROP ? dot : slash)) continue;
        if (ccpc_index(word, c->en) >= 0) { *len = (int)strlen(c->en); return c; }
        if (ccpc_index(word, c->fr) >= 0) { *len = (int)strlen(c->fr); return c; }
    }
    return NULL;
}
