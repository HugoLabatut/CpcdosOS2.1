/* Decoupage en lignes, drapeaux \#... et reperage des substitutions. */
#include "internal.h"

/* --- Lignes (CpcdosCP.bas:13522-13560 et 13723-13760) --------------------- */

static int find_from(ccpc_str b, int from, const char *w)
{
    int i = ccpc_index_exact(ccpc_sub(b, from, b.n), w);
    return i < 0 ? -1 : i + from;
}

static int is_comment(ccpc_str s)
{
    if (s.n >= 4 && ccpc_index(ccpc_sub(s, 0, 4), "REM/") == 0) return 1;
    if (s.n >= 3 && s.p[0] == '/' && s.p[1] == '/' &&
        (s.p[2] == ' ' || s.p[2] == '\t' || s.p[2] == '/')) return 1;
    return s.n >= 2 && s.p[0] == '\'' && (s.p[1] == ' ' || s.p[1] == '\'');
}

static int next_line(ccpc_str b, int *pos, ccpc_str *out)
{
    int at = *pos, eol;
    if (at >= b.n) return 0;
    eol = find_from(b, at, "\r\n");
    if (eol >= 0) {
        *out = ccpc_sub(b, at, eol);
        *pos = eol + 2;
    } else {
        /* Derniere ligne sans CRLF : l'interpreteur perd ses 2 derniers octets
         * (trace lignes_1). Un CR ou LF isole avant la fin l'y ferait boucler
         * sans fin : on le traite ici comme un caractere ordinaire. */
        *out = ccpc_sub(b, at, b.n - 2);
        *pos = b.n;
    }
    return 1;
}

void ccpc_split_lines(ccpc_ctx *c, ccpc_str buf)
{
    ccpc_unit *u = c->u;
    ccpc_str s;
    int pos = 0, n = 0, start = 0;
    while (next_line(buf, &pos, &s)) n++;
    u->lines = ccpc_alloc(c, sizeof *u->lines * (size_t)(n + 1));
    u->nlines = n;
    for (pos = 0, n = 0; start = pos, next_line(buf, &pos, &s); n++) {
        s = ccpc_ltrim(s);
        u->lines[n].text = s;
        u->lines[n].ignored = s.n < 3 || is_comment(s);
        if (pos == buf.n && buf.n - start >= 2 && buf.p[buf.n - 1] != '\n' &&
            !is_comment(ccpc_ltrim(ccpc_sub(buf, start, buf.n))) &&
            ccpc_trim(ccpc_sub(buf, start, buf.n)).n)
            ccpc_report(c, n + 1, 0, "fin de fichier sans CRLF : l'interpreteur perd les 2 derniers caracteres");
        if (ccpc_lindex(s, '\n') >= 0 || ccpc_lindex(s, '\r') >= 0)
            ccpc_report(c, n + 1, 0, "CR ou LF isole : les lignes sont lues comme une seule");
    }
}

/* --- Une ligne (LANGAGE.md 3, etapes 3 a 9) -------------------------------- */

ccpc_lexed ccpc_lex_line(ccpc_str line)
{
    static const struct { const char *word; unsigned flag; } flags[] = {
        { "\\#NON-VAR", CCPC_NO_VAR }, { "\\#NO-VAR", CCPC_NO_VAR },
        { "\\#NO-FN", CCPC_NO_FN }, { "\\#NON-FN", CCPC_NO_FN },
        { "\\#PAUSE", CCPC_PAUSE }, { "\\#SAMEID", CCPC_SAMEID }
    };
    ccpc_lexed l;
    int i, open, close, cmd;
    l.text = line;
    l.flags = 0;
    for (i = 0; i < 6; i++) {
        int at;
        if (i < 4 && (l.flags & (CCPC_NO_VAR | CCPC_NO_FN))) continue;  /* exclusifs */
        at = ccpc_index(l.text, flags[i].word);
        if (at >= 0) { l.text = ccpc_sub(l.text, 0, at); l.flags |= flags[i].flag; }
    }
    l.call = ccpc_index(l.text, "/F:");
    if (l.call >= 0) {
        open = ccpc_lindex(l.text, '(');
        close = ccpc_lindex(l.text, ')');
        cmd = ccpc_index(l.text, "CMD/") >= 0 &&
              (ccpc_index(l.text, "/CMD") >= 0 || ccpc_index(l.text, "/THREAD") >= 0);
        if ((l.flags & CCPC_NO_FN) || cmd || open < l.call || close < open) l.call = -1;
    }
    l.calc = ccpc_index(ccpc_sub(l.text, 0, l.call >= 0 ? l.call : l.text.n), "/C(");
    return l;
}

static ccpc_part *push(ccpc_ctx *c, ccpc_part ***tail, ccpc_part_kind kind, ccpc_str text)
{
    ccpc_part *p = ccpc_alloc(c, sizeof *p);
    p->kind = kind;
    p->text = text;
    **tail = p;
    *tail = &p->next;
    return p;
}

/* %NOM% : un espace entre les deux % annule l'ouverture, \% est litteral et
 * %% est saute (LANGAGE.md 4.2) */
static ccpc_part **scan_vars(ccpc_ctx *c, ccpc_part **tail, ccpc_str s, unsigned flags)
{
    int lit = 0, open = -1, i;
    if (flags & CCPC_NO_VAR) {
        if (s.n) push(c, &tail, CCPC_P_LIT, s);
        return tail;
    }
    for (i = 0; i < s.n; i++) {
        if (s.p[i] == ' ') open = -1;
        if (s.p[i] != '%' || (i > 0 && s.p[i - 1] == '\\')) continue;
        if (open < 0) { open = i; continue; }
        if (i > open + 1) {
            if (open > lit) push(c, &tail, CCPC_P_LIT, ccpc_sub(s, lit, open));
            push(c, &tail, CCPC_P_VAR, ccpc_sub(s, open + 1, i));
            lit = i + 1;
        }
        open = -1;
    }
    if (s.n > lit) push(c, &tail, CCPC_P_LIT, ccpc_sub(s, lit, s.n));
    return tail;
}

static void parse_call(ccpc_ctx *c, ccpc_part **tail, const ccpc_lexed *l)
{
    ccpc_str t = l->text, args;
    int open = ccpc_lindex(t, '('), close = ccpc_lindex(t, ')'), i, from, n = 1;
    ccpc_part *p = push(c, &tail, CCPC_P_CALL, ccpc_sub(t, l->call + 3, open));
    if (ccpc_trim(ccpc_sub(t, close + 1, t.n)).n)
        ccpc_report(c, c->line, 0, "texte perdu apres l'appel /F:");
    if (ccpc_index(p->text, "CPC.") > 0)
        ccpc_report(c, c->line, 0, "nom contenant \"CPC.\" : traite comme une fonction du noyau");
    args = ccpc_sub(t, open + 1, close);
    if (!args.n) return;
    for (i = 0; i < args.n; i++) if (args.p[i] == ',') n++;
    p->args = ccpc_alloc(c, sizeof *p->args * (size_t)n);
    for (i = from = 0; i <= args.n; i++) {
        if (i < args.n && args.p[i] != ',') continue;
        p->args[p->nargs].src = ccpc_ltrim(ccpc_sub(args, from, i));
        /* Substitues avec la cle de l'appelant, meme sous \#NO-VAR */
        scan_vars(c, &p->args[p->nargs].parts, p->args[p->nargs].src, 0);
        p->nargs++;
        from = i + 1;
    }
}

ccpc_tpl ccpc_template(ccpc_ctx *c, const ccpc_lexed *l, int from, int to)
{
    ccpc_tpl t = { { 0, 0 }, 0 };
    ccpc_part **tail = &t.parts;
    int end = to;
    t.src = ccpc_sub(l->text, from, to);
    if (l->call >= from && l->call < end) end = l->call;
    if (l->calc >= from && l->calc < end) {
        /* Tout ce qui suit /C( est absorbe par le calcul, appel /F: compris */
        ccpc_part *p;
        ccpc_part **inner;
        tail = scan_vars(c, tail, ccpc_sub(l->text, from, l->calc), l->flags);
        p = push(c, &tail, CCPC_P_CALC, ccpc_sub(l->text, l->calc + 3, to));
        p->args = ccpc_alloc(c, sizeof *p->args);
        p->nargs = 1;
        p->args->src = p->text;
        inner = scan_vars(c, &p->args->parts, ccpc_sub(l->text, l->calc + 3, end), l->flags);
        if (end < to) parse_call(c, inner, l);
        return t;
    }
    tail = scan_vars(c, tail, ccpc_sub(l->text, from, end), l->flags);
    if (end < to) parse_call(c, tail, l);
    return t;
}

int ccpc_has_dynamic(const ccpc_tpl *t)
{
    const ccpc_part *p;
    for (p = t->parts; p; p = p->next) if (p->kind != CCPC_P_LIT) return 1;
    return 0;
}
