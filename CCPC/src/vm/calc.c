/* Portage exact de CCP_Calcul (Services.bas:1342).
 *
 * L'original reecrit un texte et accumule des cas particuliers. Ses resultats
 * faux font partie du contrat de compatibilite (LANGAGE.md 8) : la structure,
 * les noms et les indices a partir de 1 sont donc gardes tels quels. Toute
 * simplification doit repasser les traces calc_* de tests/traces. */
#include "vm.h"
#include <stdlib.h>
#include <string.h>

#define MAXLEN 2048

typedef struct { char p[MAXLEN + 1]; int n; } text;

static void set(text *d, const char *s, int n)
{
    if (n < 0) n = 0;
    if (n > MAXLEN) n = MAXLEN;
    memmove(d->p, s, (size_t)n);
    d->n = n;
    d->p[n] = 0;
}
static void sets(text *d, const char *s) { set(d, s, (int)strlen(s)); }
static void add(text *d, const char *s, int n)
{
    if (n > MAXLEN - d->n) n = MAXLEN - d->n;
    memmove(d->p + d->n, s, (size_t)n);
    d->n += n;
    d->p[d->n] = 0;
}
static void adds(text *d, const char *s) { add(d, s, (int)strlen(s)); }

/* MID(s, start, len) : len < 0 = jusqu'a la fin */
static void mid(text *d, const text *s, int start, int len)
{
    if (start < 1 || start > s->n) { set(d, "", 0); return; }
    if (len < 0 || len > s->n - start + 1) len = s->n - start + 1;
    set(d, s->p + start - 1, len);
}
static int instr(int start, const text *s, const char *w)
{
    int n = (int)strlen(w), i;
    if (start < 1) return 0;
    for (i = start - 1; i + n <= s->n; i++)
        if (s->p[i] == w[0] && (n == 1 || !memcmp(s->p + i + 1, w + 1, (size_t)n - 1))) return i + 1;
    return 0;
}
/* INSTRREV(s, w, start) : start < 0 = depuis la fin, 0 = introuvable */
static int instrrev(const text *s, const char *w, int start)
{
    int n = (int)strlen(w), i = s->n - n;
    if (!start) return 0;
    if (start > 0 && start - 1 < i) i = start - 1;
    for (; i >= 0; i--)
        if (s->p[i] == w[0] && (n == 1 || !memcmp(s->p + i + 1, w + 1, (size_t)n - 1))) return i + 1;
    return 0;
}
static int is(const text *s, const char *w)
{
    int i;
    for (i = 0; i < s->n && w[i]; i++) if (ccpc_upper(s->p[i]) != w[i]) return 0;
    return i == s->n && !w[i];
}

typedef struct { text res, cap, cap_av, c1, c2, p1, p3, t; } work;

/* Cas courants : /C(a op b op c...), entiers positifs courts, sans parentheses.
 * Meme resultat que l'algorithme complet, sans texte ; tests/fuzz.c compare les
 * deux. Comme lui, prend d'abord toutes les *, puis les /, les + et les - :
 * 9-2+3 donne 4. Renvoie la taille du resultat, 0 pour laisser faire l'original. */
static int quick(ccpc_str line, int start, char num[32])
{
    static const char signs[] = "*/+-";
    const char *p = line.p + start + 3, *end = line.p + line.n;
    double v[8], r = 0;
    char op[8];
    int k = 0, i, s, n;
    for (;;) {
        long x = 0;
        int d = 0;
        while (p < end && *p == ' ') p++;
        for (; p < end && *p >= '0' && *p <= '9' && d < 9; p++, d++) x = x * 10 + *p - '0';
        if (!d || k == 8) return 0;
        while (p < end && *p == ' ') p++;
        v[k] = (double)x;
        if (p == end) return 0;
        if (*p == ')') break;
        if (*p != '+' && *p != '-' && *p != '*' && *p != '/') return 0;
        op[k++] = *p++;
    }
    if (end - p != 1 || !k) return 0;
    for (s = 0; s < 4; s++) for (i = 0; i < k; i++) {
        if (op[i] != signs[s]) continue;
        if (s == 1 && v[i + 1] == 0) return 0;
        r = s == 0 ? v[i] * v[i + 1] : s == 1 ? v[i] / v[i + 1] : s == 2 ? v[i] + v[i + 1] : v[i] - v[i + 1];
        k--;
        /* Un resultat intermediaire repasse par le texte dans l'original */
        if (k && (r < 0 || r >= 1e9 || r != (double)(long)r)) return 0;
        v[i] = r;
        for (n = i; n < k; n++) { op[n] = op[n + 1]; v[n + 1] = v[n + 2]; }
        i--;
    }
    n = ccpvm_str(r, num);
    /* Un signe dans le resultat relance l'original : 1e+16 devient 17 */
    for (i = 0; i < n; i++) if (num[i] == '-' || num[i] == '+') return 0;
    return n;
}

/* OP_CALC : le cas courant sans tampon intermediaire, NULL sinon */
rstr *calc_quick(const rstr *v)
{
    ccpc_str src;
    rstr *r;
    char num[32];
    int start, n;
    src.p = v->p;
    src.n = v->n;
    start = ccpc_index(src, "/C(");
    if (start < 0 || !(n = quick(src, start, num)) || !(r = rs_alloc(start + n))) return NULL;
    memcpy(r->p, v->p, (size_t)start);
    memcpy(r->p + start, num, (size_t)n + 1);
    return r;
}

static int calc(ccpvm_buf *line, int shortcut)
{
    static const char *const signs[] = { "*", "/", "+", "-" };
    work *w;
    ccpc_str src;
    int start, i, loop, pos_op, op_ap = 0, op_av = 0, go_on = 0, minus, action, dbl;
    int last_par, next_par, tab[9], lo, hi, pass, pos;
    char num[32];

    src.p = line->p;
    src.n = line->n;
    start = ccpc_index(src, "/C(");
    if (start < 0) return 1;
    if (shortcut && (i = quick(src, start, num)) != 0) {
        line->n = start;
        return ccpvm_puts(line, num, i);
    }
    w = malloc(sizeof *w);
    if (!w) return 0;
    w->res.n = w->cap.n = w->cap_av.n = w->c1.n = w->c2.n = w->p1.n = w->p3.n = w->t.n = 0;
    w->cap.p[0] = 0;
    for (i = start; i < line->n && w->res.n < MAXLEN; i++)
        if (line->p[i] != ' ') w->res.p[w->res.n++] = line->p[i];
    w->res.p[w->res.n] = 0;

    for (loop = 1; loop <= 1024; loop++) {
        double a, b, r = 0;
        minus = 0;
        last_par = instrrev(&w->res, "(", -1) + 1;
        next_par = instr(last_par, &w->res, ")");
        if (last_par > 0 && next_par > 0) mid(&w->cap, &w->res, last_par, next_par - last_par);
        if (w->cap.n < 3) break;

        for (action = 1; action <= 4; action++)
            if ((pos_op = instr(1, &w->cap, signs[action - 1])) > 0) break;
        if (action > 4) { action = 0; pos_op = 0; }

        if (op_av != -2316) {
            op_ap = op_av = 0;
        } else {
            pos_op = op_ap;
            op_av = op_ap = 0;
            if (instr(1, &w->cap, "-") == 1) { action = 3; minus = 1; }
        }
        dbl = 0;
        if (instr(1, &w->cap, "*-") > 0) { action = 1; dbl = 1; }

        if (pos_op < 2) {
            if (go_on == 3) break;
            go_on = 3;
            if (instr(last_par, &w->res, "*") > 0) go_on = 1;
            if (instr(last_par, &w->res, "/") > 0) go_on = 1;
            if (instr(last_par, &w->res, "+") > 0) go_on = 1;
            if (instr(last_par, &w->res, "-") > last_par) go_on = 1;
        }
        lo = 255;
        hi = 0;
        for (i = 1; i <= 4; i++) {
            tab[i] = instr(pos_op + 1 + dbl, &w->cap, signs[i - 1]);
            tab[i + 4] = instrrev(&w->cap, signs[i - 1], pos_op - 1);
            if (tab[i] > 0 && tab[i] < lo) lo = tab[i];
            if (tab[i + 4] > hi) hi = tab[i + 4];
        }
        op_ap = lo;
        op_av = hi;
        if (pos_op == 0 && op_ap == 255 && op_av == 0) break;
        if (pos_op <= 0) {
            /* L'original coupe ici avec la position de /C(, toujours 1 */
            mid(&w->res, &w->cap, 1 + 3, -1);
            break;
        }

        set(&w->cap_av, w->cap.p, w->cap.n);
        adds(&w->cap_av, ")");
        if (op_av > 0) {
            mid(&w->c1, &w->cap, op_av + 1, pos_op - op_av - 1);
        } else {
            mid(&w->c1, &w->cap, 1, pos_op - 1);
            if (!w->c1.n && tab[4] > 0) op_av = -2316;
        }
        /* Vrai aussi pour NaN : comparaison x87 */
        a = ccpvm_val(w->c1.p, w->c1.n);
        if (!(a < 0 || a > 0)) sets(&w->c1, "0");
        if (op_ap < 255 && op_ap > pos_op + 1) mid(&w->c2, &w->cap, pos_op + 1, op_ap - pos_op - 1);
        else mid(&w->c2, &w->cap, pos_op + 1, -1);
        if (minus) {
            set(&w->t, w->c1.p, w->c1.n);
            sets(&w->c1, "-");
            add(&w->c1, w->t.p, w->t.n);
        }
        if (is(&w->c1, "/C(*") || is(&w->c1, "/C(/") || is(&w->c1, "/C(+") || is(&w->c1, "/C(-"))
            sets(&w->c1, "0");
        if (instr(1, &w->cap, "-") == 1 && action == 3) action = 4;

        a = ccpvm_val(w->c1.p, w->c1.n);
        b = ccpvm_val(w->c2.p, w->c2.n);
        if (action == 1) r = a * b;
        if (action == 2) r = a / b;
        if (action == 3) r = a + b;
        if (action == 4) r = a - b;
        ccpvm_str(r, num);
        sets(&w->cap, num);

        pass = 0;
        if (op_av > 0) {
            mid(&w->p1, &w->res, 1, last_par + op_av - 1);
            if (instrrev(&w->p1, "(", -1) >= w->p1.n) set(&w->p1, w->p1.p, w->p1.n - 1);
        } else {
            mid(&w->p1, &w->res, 1, last_par - 1);
            if (instrrev(&w->p1, "(", -1) >= w->p1.n) {
                if (instrrev(&w->p1, "C(", -1) >= w->p1.n - 1) {
                    pass = 1;
                } else if (instrrev(&w->p1, "*(", -1) >= w->p1.n - 1 ||
                           instrrev(&w->p1, "/(", -1) >= w->p1.n - 1 ||
                           instrrev(&w->p1, "+(", -1) >= w->p1.n - 1 ||
                           instrrev(&w->p1, "-(", -1) >= w->p1.n - 1) {
                    pass = 1;
                    set(&w->p1, w->p1.p, w->p1.n - 1);
                }
            }
        }
        if (!pass) {
            static const char *const from[] = { "*(-", "/(-", "+(-", "-(-" };
            static const char *const to[] = { "*-", "/-", "-", "+" };
            for (i = 0; i < 4; i++)
                if (instrrev(&w->p1, from[i], -1) > 0) {
                    set(&w->p1, w->p1.p, w->p1.n - 3);
                    adds(&w->p1, to[i]);
                }
        }
        if (op_ap > 0) {
            mid(&w->p3, &w->res, next_par + 1, -1);
            if (!w->p3.n) mid(&w->p3, &w->cap_av, op_ap, -1);
        } else {
            mid(&w->p3, &w->res, next_par, -1);
        }
        pos = instrrev(&w->p1, "((", -1);
        if (pos >= w->p1.n - 1) {
            /* pos vaut 0 quand p1 est vide ou fait 1 caractere */
            mid(&w->t, &w->p1, pos + 1, -1);
            set(&w->p1, w->p1.p, pos);
            adds(&w->p1, "0+");
            add(&w->p1, w->t.p, w->t.n);
        }
        if (w->p3.n && instr(1, &w->p3, "))") >= w->p3.n - 1) {
            pos = instrrev(&w->p3, "))", -1);
            mid(&w->t, &w->p3, pos + 1, -1);
            set(&w->p3, w->p3.p, pos);
            adds(&w->p3, "+0");
            add(&w->p3, w->t.p, w->t.n);
        }
        i = 0;
        if (is(&w->p1, "/C(-") && w->cap.p[0] == '-') { set(&w->p1, "", 0); i = 1; }
        set(&w->res, w->p1.p, w->p1.n);
        add(&w->res, w->cap.p + i, w->cap.n - i);
        /* P2_Calc est une copie : AlgoCapture garde son signe */
        add(&w->res, w->p3.p, w->p3.n);
        if (instr(1, &w->res, "(") > 0 && !instr(1, &w->res, ")")) adds(&w->res, ")");
    }
    src.p = w->res.p;
    src.n = w->res.n;
    pos = ccpc_index(src, "/C(");
    if (pos >= 0) {
        mid(&w->t, &w->res, pos + 1 + 3, -1);
        if (instr(1, &w->t, ")") >= w->t.n) set(&w->t, w->t.p, w->t.n - 1);
        set(&w->res, w->t.p, w->t.n);
    }
    line->n = start;
    i = ccpvm_puts(line, w->res.p, w->res.n);
    free(w);
    return i;
}

int ccpvm_calc(ccpvm_buf *line) { return calc(line, 1); }
int ccpvm_calc_full(ccpvm_buf *line) { return calc(line, 0); }
