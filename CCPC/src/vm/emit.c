/* Arbre -> bytecode, une ligne source a la fois.
 *
 * Une ligne n'est compilee que si son decoupage ne depend pas des valeurs ;
 * sinon elle devient EVAL. Les IF/ multilignes, GOTO/ et fonctions gardent la
 * pile d'etats du noyau : GOTO/ hors d'un bloc n'y a donc pas de cas special. */
#include "vm.h"
#include <stdlib.h>
#include <string.h>

typedef struct {
    ccpvm *vm;
    chunk *c;
    ccpc_node **node;                       /* par indice de ligne */
    ccpc_str t;                             /* texte de la ligne, sans drapeaux */
    int depth, ok, oom;                     /* depth : hauteur de la pile de valeurs */
    int in_if;                              /* la ligne est un IF/ */
    struct { unsigned at; int line; } *fix;
    int nfix, capfix;
} emitter;

#define MASK (T_PCT | T_CALC | T_META)

static ccpc_str mk(const char *p, int n) { ccpc_str s; s.p = p; s.n = n; return s; }

/* --- Emission ---------------------------------------------------------------- */

static void byte(emitter *e, unsigned v)
{
    chunk *c = e->c;
    if (c->ncode == c->capcode) {
        unsigned cap = c->capcode ? c->capcode * 2 : 1024;
        unsigned char *p = realloc(c->code, cap);
        if (!p) { e->oom = 1; return; }
        c->code = p;
        c->capcode = cap;
    }
    c->code[c->ncode++] = (unsigned char)v;
}
static void half(emitter *e, unsigned v) { byte(e, v); byte(e, v >> 8); }
static void word(emitter *e, unsigned v) { half(e, v); half(e, v >> 16); }

/* Agrandit un tableau dont la taille double aux puissances de 2 */
static void *grow(emitter *e, void *p, int n, size_t size)
{
    void *q;
    if (n & (n - 1)) return p;
    q = realloc(p, (size_t)(n ? n * 2 : 1) * size);
    if (!q) e->oom = 1;
    return q;
}

static int constant(emitter *e, const char *p, int n)
{
    chunk *c = e->c;
    rstr **q;
    int i;
    for (i = c->nk - 1; i >= 0 && i > c->nk - 64; i--)
        if (c->k[i]->n == n && !memcmp(c->k[i]->p, p, (size_t)n)) return i;
    if (c->nk > 65534) { e->ok = 0; return 0; }
    q = grow(e, c->k, c->nk, sizeof *q);
    if (!q) return 0;
    c->k = q;
    c->k[c->nk] = rs_new(p, n);
    if (!c->k[c->nk]) { e->oom = 1; return 0; }
    return c->nk++;
}

static int symbol(emitter *e, ccpc_str name)
{
    chunk *c = e->c;
    sym *y = vars_sym(&e->vm->v, name.p, name.n), **q;
    int i;
    if (!y) { e->oom = 1; return 0; }
    for (i = 0; i < c->nsyms; i++) if (c->syms[i] == y) return i;
    if (c->nsyms > 65534) { e->ok = 0; return 0; }
    q = grow(e, c->syms, c->nsyms, sizeof *q);
    if (!q) return 0;
    c->syms = q;
    c->syms[c->nsyms] = y;
    return c->nsyms++;
}

static void push(emitter *e, int n)
{
    e->depth += n;
    if (e->depth > 60) e->ok = 0;
}

static void op_const(emitter *e, const char *p, int n)
{
    int k = constant(e, p, n);
    byte(e, OP_CONST);
    half(e, (unsigned)k);
    push(e, 1);
}

static void jump(emitter *e, int line)
{
    void *q;
    if (e->nfix == e->capfix) {
        q = realloc(e->fix, (size_t)(e->capfix + 64) * sizeof *e->fix);
        if (!q) { e->oom = 1; return; }
        e->fix = q;
        e->capfix += 64;
    }
    e->fix[e->nfix].at = e->c->ncode;
    e->fix[e->nfix++].line = line;
    word(e, 0);
}

/* --- Gabarits ------------------------------------------------------------------ */

static int plain_char(int c)
{
    c = ccpc_upper((unsigned char)c);
    return (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '.';
}

/* Nom utilisable directement comme symbole */
static int plain_name(ccpc_str s)
{
    int i;
    if (!s.n || !ccpc_index(ccpc_sub(s, 0, 4), "CPC.") || !ccpc_index(ccpc_sub(s, 0, 5), "_EXE_")) return 0;
    for (i = 0; i < s.n; i++) if (!plain_char(s.p[i])) return 0;
    return ccpc_index_exact(s, "..") < 0;
}

static void var_ref(emitter *e, ccpc_str name, unsigned mask, int need)
{
    const char *end = name.p + name.n + 1, *stop = e->t.p + e->t.n;
    const char *open = name.p - 1;
    if (e->in_if) mask |= T_COND;
    /* Apres un remplacement, le noyau saute un caractere : une valeur vide
     * masque alors l'ouverture de la variable suivante */
    if (end < stop && *end == '%') mask |= T_EMPTY | T_SLASH;
    if (open > e->t.p && open[-1] == '/') mask |= T_CSTART;
    if (plain_name(name)) {
        int y = symbol(e, name);
        byte(e, need ? OP_NEED : OP_VAR);
        half(e, (unsigned)y);
    } else {
        int k = constant(e, name.p, name.n);
        byte(e, need ? OP_NEEDX : OP_VARX);
        half(e, (unsigned)k);
    }
    byte(e, mask);
    if (!need) push(e, 1);
}

/* Empile les morceaux ; *calc recoit 1 si le dernier est un /C( */
static int parts(emitter *e, const ccpc_part *p, unsigned mask, int *calc)
{
    int n = 0;
    for (; p; p = p->next) {
        switch (p->kind) {
        case CCPC_P_LIT: op_const(e, p->text.p, p->text.n); n++; break;
        case CCPC_P_VAR: var_ref(e, p->text, mask, 0); n++; break;
        case CCPC_P_CALL: byte(e, OP_LOAD); byte(e, 0); push(e, 1); n++; break;
        case CCPC_P_CALC:
            op_const(e, "/C(", 3);
            n += 1 + parts(e, p->args->parts, mask, calc);
            *calc = 1;
            break;
        }
    }
    return n;
}

static void concat(emitter *e, int n, int calc)
{
    if (!n) { op_const(e, "", 0); n = 1; }
    if (n > 1) { byte(e, OP_CONCAT); byte(e, (unsigned)n); e->depth -= n - 1; }
    if (calc) byte(e, OP_CALC);
}

static void value(emitter *e, const ccpc_tpl *t, unsigned mask)
{
    int calc = 0, n = parts(e, t->parts, mask, &calc);
    concat(e, n, calc);
}

/* --- Instructions ----------------------------------------------------------------- */

static int settable(ccpc_str s, int dynamic)
{
    int i;
    if (!s.n || !ccpc_index(ccpc_sub(s, 0, 5), "_EXE_") || ccpc_index_exact(s, "..") >= 0) return 0;
    for (i = 0; i < s.n; i++)
        if (!plain_char(s.p[i]) && s.p[i] != '[' && s.p[i] != ']' && !(dynamic && s.p[i] == '%')) return 0;
    return ccpc_lindex(s, '[') < 0 || ccpc_lindex(s, '[') < ccpc_lindex(s, ']');
}

static int compare_ok(const ccpc_node *n)
{
    /* Condition reguliere : quatre guillemets, aucun operateur entre eux */
    ccpc_str q;
    int i, count = 0;
    const char *end = n->b.src.p + n->b.src.n + 1;
    if (end > n->src.p + n->src.n) return 0;
    q = mk(n->src.p, (int)(end - n->src.p));
    for (i = 0; i < q.n; i++) count += q.p[i] == '"';
    if (count != 4) return 0;
    for (i = 0; i < n->a.src.n; i++) if (strchr("=<>~!", n->a.src.p[i])) return 0;
    for (i = 0; i < n->b.src.n; i++) if (strchr("=<>~!", n->b.src.p[i])) return 0;
    return 1;
}

static void condition(emitter *e, const ccpc_node *n)
{
    value(e, &n->a, MASK);
    value(e, &n->b, MASK);
}

static void stmt(emitter *e, const ccpc_node *n, int inside, int in_else)
{
    const ccpc_cmd *cmd = n->cmd;
    int line, calc = 0, k, y;
    if (n->flags & ~(unsigned)(CCPC_GUARD | CCPC_HOIST)) { e->ok = 0; return; }
    switch (n->kind) {
    case CCPC_N_SET:
        if (n->a.src.p[-1] == '=' && n->a.parts && n->a.parts->kind != CCPC_P_LIT) break;
        if (n->a.src.p[-1] == '=' && n->a.src.n && n->a.src.p[0] == ' ') break;
        if (settable(n->name, 0)) {
            value(e, &n->a, MASK);
            y = symbol(e, n->name);
            byte(e, OP_SET);
            half(e, (unsigned)y);
            e->depth--;
            return;
        }
        if (!settable(n->name, 1)) break;
        value(e, &n->b, MASK | T_NAME);
        value(e, &n->a, MASK);
        byte(e, OP_SETD);
        e->depth -= 2;
        return;
    case CCPC_N_INC: case CCPC_N_DEC:
        if (!plain_name(n->name)) break;
        y = symbol(e, n->name);
        byte(e, n->kind == CCPC_N_INC ? OP_INC : OP_DEC);
        half(e, (unsigned)y);
        return;
    case CCPC_N_GOTO:
        if (ccpc_has_dynamic(&n->a)) break;
        if (in_else) return;                /* sans effet dans le noyau */
        line = ccpc_find_label(e->c->u, n->a.src);
        byte(e, OP_JMP);
        jump(e, line ? line : e->c->u->nlines);
        return;
    case CCPC_N_RETURN:
        if (inside) break;
        value(e, &n->a, MASK);
        byte(e, OP_RET);
        e->depth--;
        return;
    case CCPC_N_STOP:
        if (inside) break;
        byte(e, OP_STOP);
        return;
    case CCPC_N_IF: {
        unsigned hole, end;
        if (!compare_ok(n)) break;
        if (n->mode) {
            if (inside || n->orelse_inline) break;
            condition(e, n);
            byte(e, OP_IFB);
            byte(e, (unsigned)n->op);
            jump(e, skip_block(e->c->u, n->line, 2));
            e->depth -= 2;
            return;
        }
        if (!n->body) break;
        condition(e, n);
        byte(e, OP_JNOT);
        byte(e, (unsigned)n->op);
        hole = e->c->ncode;
        word(e, 0);
        e->depth -= 2;
        stmt(e, n->body, 1, in_else);
        if (n->orelse) {
            unsigned skip;
            byte(e, OP_JMP);
            skip = e->c->ncode;
            word(e, 0);
            end = e->c->ncode;
            if (!e->oom) for (k = 0; k < 4; k++) e->c->code[hole + (unsigned)k] = (unsigned char)(end >> 8 * k);
            hole = skip;
            stmt(e, n->orelse, 1, 1);
        }
        end = e->c->ncode;
        if (!e->oom) for (k = 0; k < 4; k++) e->c->code[hole + (unsigned)k] = (unsigned char)(end >> 8 * k);
        return;
    }
    case CCPC_N_CMD: case CCPC_N_PROP: case CCPC_N_GUIBLOCK:
        if (cmd->form == CCPC_F_END || n->flags & CCPC_PAUSE) break;
        if (cmd->form == CCPC_F_OPTS && (ccpc_index(n->a.src, "/SET.") >= 0 || ccpc_index(n->a.src, "/FIX.") >= 0)) {
            int level = ccpc_has_dynamic(&n->a) ? 0 : level_option(n->a.src);
            if (!level || inside) break;
            byte(e, OP_LEVEL);
            byte(e, (unsigned)level);
            return;
        }
        op_const(e, n->src.p, (int)(n->a.src.p - n->src.p));
        k = 1 + parts(e, n->a.parts, MASK, &calc);
        concat(e, k, calc);
        byte(e, OP_SYS);
        half(e, (unsigned)cmd->index);
        byte(e, (unsigned)inside);
        e->depth--;
        return;
    default: break;
    }
    e->ok = 0;
}

/* --- Appels /F: ---------------------------------------------------------------------- */

static void call(emitter *e, const ccpc_lexed *l)
{
    chunk *c = e->c;
    call_site *s, *q;
    ccpc_str raw;
    int open = ccpc_lindex(l->text, '('), close = ccpc_lindex(l->text, ')');
    if (c->ncalls > 65534) { e->ok = 0; return; }
    q = grow(e, c->calls, c->ncalls, sizeof *q);
    if (!q) return;
    c->calls = q;
    s = &c->calls[c->ncalls];
    memset(s, 0, sizeof *s);
    s->name = ccpc_sub(l->text, l->call + 3, open);
    s->raw = raw = ccpc_sub(l->text, open + 1, close);
    if (raw.n) for (;;) {
        int at = ccpc_lindex(raw, ',');
        ccpc_str a = ccpc_sub(raw, 0, at < 0 ? raw.n : at);
        while (a.n && a.p[0] == ' ') { a.p++; a.n--; }
        s->args[s->nargs].text = a;
        if (ccpc_lindex(a, '%') < 0 && ccpc_lindex(a, '\\') < 0) {
            s->args[s->nargs].k = rs_new(a.p, a.n);
            if (!s->args[s->nargs].k) e->oom = 1;
        } else if (a.n > 2 && a.p[0] == '%' && a.p[a.n - 1] == '%' && plain_name(ccpc_sub(a, 1, a.n - 1))) {
            s->args[s->nargs].s = vars_sym(&e->vm->v, a.p + 1, a.n - 2);
        }
        s->nargs++;
        if (at < 0 || s->nargs == 24) break;
        raw = ccpc_sub(raw, at + 1, raw.n);
    }
    byte(e, OP_CALL);
    half(e, (unsigned)c->ncalls++);
    push(e, 1);
}

/* --- Une ligne -------------------------------------------------------------------------- */

/* Les %...% sont bien apparies et aucun texte fixe ne peut s'assembler avec
 * une valeur pour former un mot-cle */
static int regular(const emitter *e, ccpc_str s)
{
    int i, open = -1;
    if (ccpc_index_exact(s, "\\#") >= 0 || ccpc_index_exact(s, "\\%") >= 0 || ccpc_index_exact(s, "##") >= 0 ||
        ccpc_index(s, "/FN:") >= 0) return 0;
    for (i = 0; i < s.n; i++) {
        if (s.p[i] == ' ' && open >= 0) return 0;
        if (s.p[i] != '%') continue;
        if (open < 0) {
            if (i > 1 && ccpc_upper(s.p[i - 1]) == 'C' && s.p[i - 2] == '/') return 0;
            open = i;
        } else {
            int k = i + 1;
            if (i == open + 1) return 0;
            open = -1;
            /* "%X%SE:" pourrait donner else: */
            while (k < s.n && ccpc_upper(s.p[k]) >= 'A' && ccpc_upper(s.p[k]) <= 'Z') k++;
            if (e->in_if && k < s.n && s.p[k] == ':') return 0;
        }
    }
    return open < 0;
}

/* END/ IF et END/ FUNCTION : 1, 2 ; 0 sinon */
static int end_kind(ccpc_str t)
{
    int len;
    const ccpc_cmd *cmd;
    ccpc_str w, p;
    int sp = ccpc_lindex(t, ' ');
    if (sp <= 0 || t.p[0] == '@' || ccpc_lindex(t, '%') >= 0 || ccpc_index(t, "/C(") >= 0 ||
        ccpc_index(t, "/F:") >= 0 || ccpc_index_exact(t, "\\#") >= 0) return 0;
    w = ccpc_sub(t, 0, sp);
    cmd = ccpc_find_cmd(w, &len);
    if (!cmd || cmd->form != CCPC_F_END) return 0;
    p = ccpc_sub(t, len + 1, t.n);
    while (p.n && p.p[p.n - 1] == ' ') p.n--;
    while (p.n && p.p[0] == ' ') { p.p++; p.n--; }
    if (p.n == 2 && (!ccpc_index(p, "SI") || !ccpc_index(p, "IF"))) return 1;
    return ccpc_index(p, "FONCTION") >= 0 || ccpc_index(p, "FUNCTION") >= 0 ? 2 : 0;
}

static int is_label(ccpc_str s)
{
    int len;
    ccpc_str w = ccpc_sub(s, 0, ccpc_lindex(s, ' ') < 0 ? s.n : ccpc_lindex(s, ' '));
    return s.p[0] == ':' && ccpc_rindex(s, ':') > 0 && ccpc_lindex(s, '%') < 0 && ccpc_index_exact(s, "\\#") < 0 &&
           ccpc_index(s, "/F:") < 0 && ccpc_index(s, "/C(") < 0 && !ccpc_find_cmd(w, &len);
}

/* Emet la ligne ; 0 si elle doit rester une EVAL */
static int line_code(emitter *e, int i)
{
    ccpc_str s = e->c->u->lines[i].text, main;
    const ccpc_node *n = e->node[i];
    ccpc_lexed l;
    int kind;

    e->depth = 0;
    e->ok = 1;
    if (s.n < 3) return 1;
    /* Le noyau ote les espaces puis les tabulations, une seule fois */
    if (s.p[0] == ' ' || s.p[0] == '\t') return 0;
    if (is_label(s)) return 1;
    kind = end_kind(s);
    if (kind) { byte(e, kind == 1 ? OP_ENDIF : OP_STOP); return 1; }
    if (!n) return 0;
    l = ccpc_lex_line(s);
    if (l.flags || l.text.n != s.n) return 0;
    e->t = s;
    e->in_if = n->kind == CCPC_N_IF;
    if (n->kind == CCPC_N_FUNC) {
        if (l.call >= 0 || l.calc >= 0 || ccpc_lindex(s, '%') >= 0) return 0;
        byte(e, OP_FUNC);
        jump(e, skip_function(e->c->u, i + 1));
        return 1;
    }
    main = ccpc_sub(s, 0, l.call >= 0 ? l.call : s.n);
    if (!regular(e, main)) return 0;
    if (e->in_if) {
        ccpc_str then;
        int at = ccpc_index(s, "ALORS:"), tl = 6, has_else, k, open = -1;
        if (at < 0) { at = ccpc_index(s, "THEN:"); tl = 5; }
        then = ccpc_sub(s, 0, at);
        if (ccpc_index(then, "ELSE:") >= 0 || ccpc_index(then, "SINON:") >= 0) return 0;
        then = ccpc_sub(s, at + tl, s.n);
        has_else = ccpc_index(then, "ELSE:") >= 0 || ccpc_index(then, "SINON:") >= 0;
        if ((l.call >= 0 || l.calc >= 0) && (has_else || at > (l.call >= 0 ? l.call : l.calc) || (l.calc >= 0 && l.calc < at)))
            return 0;
        if (l.calc >= 0)
            for (k = l.calc + 3; k < main.n; k++) {
                if (s.p[k] == '%') open = open < 0 ? 0 : -1;
                else if (open < 0 && !strchr("0123456789+-*/(). ", s.p[k])) return 0;
            }
        if (l.call >= 0) call(e, &l);
        /* Toute la ligne est substituee avant le test : une variable absente
         * d'une branche non prise annule quand meme la ligne */
        for (k = at + tl, open = -1; k < main.n; k++) {
            if (s.p[k] != '%') continue;
            if (open < 0) { open = k; continue; }
            var_ref(e, ccpc_sub(s, open + 1, k), MASK, 1);
            open = -1;
        }
    } else if (l.call >= 0) {
        call(e, &l);
        if (n->kind == CCPC_N_CALL) {
            if (l.call > 0) return 0;
            byte(e, OP_EVALV);
            return e->ok;
        }
    }
    if (l.call >= 0) {
        byte(e, OP_CHECK);
        byte(e, MASK | (e->in_if ? T_COND : 0));
    }
    stmt(e, n, 0, 0);
    if (l.call >= 0) byte(e, OP_DROP);
    return e->ok;
}

static void map_nodes(emitter *e, ccpc_node *n)
{
    for (; n; n = n->next) {
        if (n->line >= 1 && n->line <= e->c->u->nlines) e->node[n->line - 1] = n;
        if (n->kind == CCPC_N_IF && !n->mode) continue;     /* corps sur la meme ligne */
        map_nodes(e, n->body);
        if (n->orelse && n->orelse->line == n->line) {
            n->orelse_inline = 1;
            map_nodes(e, n->orelse->next);
        } else {
            map_nodes(e, n->orelse);
        }
    }
}

static void find_functions(emitter *e)
{
    chunk *c = e->c;
    int i;
    for (i = 0; i < c->u->nlines; i++) {
        ccpc_str s = c->u->lines[i].text, a;
        fn_def *d, *q;
        int open, close;
        if (line_is_comment(s) || (ccpc_index(s, "FUNCTION/ ") < 0 && ccpc_index(s, "FONCTION/ ") < 0)) continue;
        open = ccpc_lindex(s, '(');
        close = ccpc_rindex(s, ')');
        if (open < 0 || close < open) continue;
        q = grow(e, c->fns, c->nfns, sizeof *q);
        if (!q) return;
        c->fns = q;
        d = &q[c->nfns++];
        d->line = s;
        d->nparams = 0;
        d->body = i + 1;
        d->end = skip_function(c->u, i + 1);
        d->gui = 0;
        a = ccpc_sub(s, open + 1, close);
        while (a.n && d->nparams < 24) {
            int at = ccpc_lindex(a, ',');
            ccpc_str p = ccpc_ltrim(ccpc_sub(a, 0, at < 0 ? a.n : at));
            /* Le noyau pose les parametres sous leur nom en majuscules */
            if (!c->upper) {
                size_t k;
                c->upper = malloc(c->len);
                if (!c->upper) { e->oom = 1; return; }
                for (k = 0; k < c->len; k++) c->upper[k] = (char)ccpc_upper(c->data[k]);
            }
            if (p.n) p.p = c->upper + (p.p - c->data);
            d->params[d->nparams++] = p;
            if (at < 0) break;
            a = ccpc_sub(a, at + 1, a.n);
        }
    }
}

int chunk_compile(ccpvm *vm, chunk *c)
{
    emitter *e = calloc(1, sizeof *e);
    int i, k, ok;
    if (!e) return 0;
    e->vm = vm;
    e->c = c;
    find_functions(e);
    if (vm->flags & CCPVM_EXACT) goto done;
    e->node = calloc((size_t)c->u->nlines + 1, sizeof *e->node);
    c->line_pc = malloc(((size_t)c->u->nlines + 1) * sizeof *c->line_pc);
    if (!e->node || !c->line_pc) { e->oom = 1; goto done; }
    map_nodes(e, c->u->body);
    for (i = 0; i < c->u->nlines && !e->oom; i++) {
        ccpc_str s = c->u->lines[i].text;
        unsigned at;
        int nfix = e->nfix, ncalls = c->ncalls;
        c->line_pc[i] = c->ncode;
        if (!s.n || line_is_comment(s)) continue;
        byte(e, OP_LINE);
        word(e, (unsigned)i);
        if (line_is_else(s)) {
            byte(e, OP_ELSE);
            jump(e, skip_block(c->u, i + 1, 3));
            continue;
        }
        at = c->ncode;
        if (line_code(e, i) || e->oom) continue;
        /* Rien de ce qui a ete emis pour cette ligne n'est garde */
        while (c->ncalls > ncalls) {
            c->ncalls--;
            for (k = 0; k < c->calls[c->ncalls].nargs; k++) rs_free(c->calls[c->ncalls].args[k].k);
        }
        c->ncode = at;
        e->nfix = nfix;
        byte(e, OP_EVAL);
    }
    c->line_pc[c->u->nlines] = c->ncode;
    byte(e, OP_END);
    for (i = 0; i < e->nfix && !e->oom; i++)
        for (k = 0; k < 4; k++)
            c->code[e->fix[i].at + (unsigned)k] = (unsigned char)(c->line_pc[e->fix[i].line] >> 8 * k);
done:
    ok = !e->oom;
    free(e->node);
    free(e->fix);
    free(e);
    return ok;
}

/* --- Listing ------------------------------------------------------------------------------ */

static void quoted(FILE *f, const char *p, int n)
{
    int i;
    fputc('"', f);
    for (i = 0; i < n && i < 60; i++) {
        unsigned char c = (unsigned char)p[i];
        if (c < 32 || c > 126 || c == '"') fprintf(f, "\\x%02x", c); else fputc(c, f);
    }
    fputs(i < n ? "\"..." : "\"", f);
}

void chunk_disasm(const chunk *c, FILE *f)
{
    static const struct { const char *name, *args; } ops[] = {
#define X(name, args) { #name, args },
        CCPVM_OPS(X)
#undef X
    };
    unsigned pc = 0;
    while (pc < c->ncode) {
        const char *a = ops[c->code[pc]].args;
        unsigned at = pc;
        if (c->code[pc] == OP_LINE) {
            unsigned l = c->code[pc + 1] | c->code[pc + 2] << 8 | (unsigned)c->code[pc + 3] << 16;
            fprintf(f, "%5u: %.*s\n", l + 1, c->u->lines[l].text.n, c->u->lines[l].text.p);
            pc += 5;
            continue;
        }
        fprintf(f, "  %06x  %-7s", at, ops[c->code[pc++]].name);
        for (; *a; a++) {
            unsigned v = c->code[pc];
            if (*a == 'b') { fprintf(f, " %u", v); pc++; continue; }
            v |= (unsigned)c->code[pc + 1] << 8;
            pc += 2;
            if (*a == 'a') { v |= (unsigned)c->code[pc] << 16 | (unsigned)c->code[pc + 1] << 24; pc += 2; fprintf(f, " ->%06x", v); }
            else if (*a == 'k') { fputc(' ', f); quoted(f, c->k[v]->p, c->k[v]->n); }
            else if (*a == 's') fprintf(f, " %s", c->syms[v]->p);
            else if (*a == 'c') fprintf(f, " %.*s/%d", c->calls[v].name.n, c->calls[v].name.p, c->calls[v].nargs);
            else fprintf(f, " %u", v);
        }
        fputc('\n', f);
    }
}
