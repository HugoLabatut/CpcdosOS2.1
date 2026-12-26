/* Lignes -> arbre. Les regles suivent LANGAGE.md, bizarreries comprises. */
#include "internal.h"
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>

void ccpc_report(ccpc_ctx *c, int line, int error, const char *fmt, ...)
{
    ccpc_diag *d = ccpc_alloc(c, sizeof *d);
    va_list ap;
    d->line = line;
    d->error = error;
    va_start(ap, fmt);
    vsnprintf(d->msg, sizeof d->msg, fmt, ap);
    va_end(ap);
    if (error) c->u->nerrors++; else c->u->nwarnings++;
    *c->last_diag = d;
    c->last_diag = &d->next;
}

static ccpc_node *new_node(ccpc_ctx *c, ccpc_kind kind, const ccpc_lexed *l)
{
    ccpc_node *n = ccpc_alloc(c, sizeof *n);
    n->kind = kind;
    n->line = c->line;
    n->flags = l->flags;
    return n;
}

/* Bornes de [from, to[ sans les blancs */
static void trim_range(ccpc_str t, int *from, int *to)
{
    ccpc_str s = ccpc_trim(ccpc_sub(t, *from, *to));
    if (!s.n) { *to = *from; return; }
    *from = (int)(s.p - t.p);
    *to = *from + s.n;
}

/* --- Arguments ------------------------------------------------------------- */

static void set_params(ccpc_ctx *c, ccpc_node *n, ccpc_str s)
{
    int open = ccpc_lindex(s, '('), close = ccpc_rindex(s, ')'), i, from, count = 1;
    ccpc_str args;
    if (open < 0 || close < open) {
        ccpc_report(c, c->line, 1, "parentheses manquantes dans la declaration de fonction");
        n->name = ccpc_trim(s);
        return;
    }
    n->name = ccpc_trim(ccpc_sub(s, 0, open));
    args = ccpc_sub(s, open + 1, close);
    if (!args.n) return;
    for (i = 0; i < args.n; i++) if (args.p[i] == ',') count++;
    n->params = ccpc_alloc(c, sizeof *n->params * (size_t)count);
    for (i = from = 0; i <= args.n; i++) {
        if (i < args.n && args.p[i] != ',') continue;
        n->params[n->nparams++] = ccpc_trim(ccpc_sub(args, from, i));
        from = i + 1;
    }
    if (n->nparams > 24) ccpc_report(c, c->line, 1, "plus de 24 parametres");
}

static ccpc_node *parse_set(ccpc_ctx *c, const ccpc_lexed *l, int p, int to)
{
    static const char *const opts[] = { "/S", "/Q", "/ATOUCHE", "/WKEY", "/TOUCHE", "/KEY" };
    ccpc_node *n = new_node(c, CCPC_N_SET, l);
    ccpc_str param = ccpc_sub(l->text, p, to), name;
    int eq = ccpc_lindex(param, '='), at, i, nf, nt;

    if (eq < 0) {
        for (i = 0; i < 6; i++)
            if (ccpc_index(param, opts[i]) >= 0) {
                n->kind = CCPC_N_SETOPT;
                n->a = ccpc_template(c, l, p, to);
                return n;
            }
        at = ccpc_index(param, "++");
        n->kind = CCPC_N_INC;
        if (at < 0) { at = ccpc_index(param, "--"); n->kind = CCPC_N_DEC; }
        if (at < 0) {
            ccpc_report(c, c->line, 0, "SET/ sans '=', ++, -- ni option : sans effet");
            n->kind = CCPC_N_UNKNOWN;
            n->a = ccpc_template(c, l, p, to);
            return n;
        }
        eq = at;
    }
    nf = p;
    nt = p + eq;
    trim_range(l->text, &nf, &nt);
    name = ccpc_sub(l->text, nf, nt);
    n->name = name;
    n->b = ccpc_template(c, l, nf, nt);
    if (!name.n) ccpc_report(c, c->line, 1, "nom de variable vide");
    if (n->kind != CCPC_N_SET) return n;

    for (i = 0; i < 6; i++)
        if (ccpc_index(name, opts[i]) >= 0) {
            ccpc_report(c, c->line, 1, "'%s' avant '=' : l'affectation est refusee (AVT_048/049)", opts[i]);
            n->kind = CCPC_N_UNKNOWN;
        }
    if (ccpc_index(name, " A ") >= 0 || ccpc_index(name, " TO ") >= 0 || ccpc_index(name, "..") >= 0)
        n->kind = CCPC_N_SETRANGE;
    at = p + eq + 1;
    if (at < to && l->text.p[at] == ' ') at++;
    n->a = ccpc_template(c, l, at, to);
    return n;
}

/* --- IF/ ------------------------------------------------------------------- */

static ccpc_node *parse_stmt(ccpc_ctx *c, const ccpc_lexed *l, int from, int to);

static const struct { ccpc_op op; const char *first, *second; int skip; } ops[] = {
    { CCPC_OP_NCONTAINS, " N~= ", " !~= ", 4 }, { CCPC_OP_NLE, " N<= ", " !<= ", 4 },
    { CCPC_OP_NGE, " N>= ", " !>= ", 4 },       { CCPC_OP_NGT, " N> ", " !> ", 3 },
    { CCPC_OP_NLT, " N< ", " !< ", 3 },         { CCPC_OP_CONTAINS, " ~= ", 0, 2 },
    { CCPC_OP_GT, " > ", 0, 2 },                { CCPC_OP_LT, " < ", 0, 2 },
    { CCPC_OP_LE, " <= ", 0, 2 },               { CCPC_OP_GE, " >= ", 0, 2 },
    { CCPC_OP_EQ, " = ", " == ", 2 },           { CCPC_OP_NE, " N= ", " != ", 3 }
};

/* Le retour d'une commande placee sur la ligne du IF/ est ignore, sauf GOTO/
 * dans la branche then: (CpcdosCP.bas:9350-9400) */
static void check_inline(ccpc_ctx *c, const ccpc_node *n, int is_else)
{
    const char *what = NULL;
    if (!n) return;
    if (n->kind == CCPC_N_GOTO && is_else) what = "GOTO/ apres else:";
    if (n->kind == CCPC_N_RETURN) what = "RETURN/";
    if (n->kind == CCPC_N_STOP) what = "STOP/";
    if (n->kind == CCPC_N_FUNC || n->kind == CCPC_N_GUIBLOCK) what = "un bloc";
    if (n->kind == CCPC_N_IF && n->mode) what = "un IF/ multiligne";
    if (what) ccpc_report(c, c->line, 0, "%s sur la ligne d'un IF/ est sans effet", what);
}

/* mode = 1 : bloc multiligne, dont le corps est lu par parse_block */
static ccpc_node *parse_if(ccpc_ctx *c, const ccpc_lexed *l, int p, int to)
{
    ccpc_node *n = new_node(c, CCPC_N_IF, l);
    ccpc_str t = l->text, param = ccpc_sub(t, p, to), cond, rest;
    int then_len = 6, then_at = ccpc_index(param, "ALORS:"), else_at = -1, else_len = 6;
    const char *masked = NULL;
    int at = -1, q1, q2, body, r = 0;
    size_t i;

    if (then_at < 0) { then_at = ccpc_index(param, "THEN:"); then_len = 5; }
    if (then_at < 0) {
        ccpc_report(c, c->line, 1, "IF/ sans then: : sans effet");
        n->kind = CCPC_N_UNKNOWN;
        n->a = ccpc_template(c, l, p, to);
        return n;
    }
    cond = ccpc_sub(param, 0, then_at);
    if ((l->call >= p && l->call < p + then_at) || (l->calc >= p && l->calc < p + then_at)) {
        ccpc_report(c, c->line, 0, "/F: ou /C( dans la condition : le reste de la ligne depend du resultat");
        n->kind = CCPC_N_EVAL;
        n->a = ccpc_template(c, l, 0, t.n);
        return n;
    }
    for (i = 0; i < sizeof ops / sizeof *ops && at < 0; i++) {
        /* La recherche porte sur toute la ligne : un " = " place apres then:
         * masque un " == " de la condition (trace vm_A3, X1.CPC ligne 49) */
        at = ccpc_index_exact(param, ops[i].first);
        if (at < 0 && ops[i].second) at = ccpc_index_exact(param, ops[i].second);
        else if (at >= then_at && ops[i].second && ccpc_index_exact(cond, ops[i].second) >= 0) masked = ops[i].first;
        if (at >= then_at) at = -1;
        if (at >= 0) { n->op = ops[i].op; r = at + ops[i].skip; }
    }
    q1 = at < 0 ? -1 : ccpc_lindex(ccpc_sub(cond, 0, at), '"');
    q2 = at < 0 ? -1 : ccpc_rindex(ccpc_sub(cond, 0, at), '"');
    if (at < 0 || q1 == q2) {
        if (at < 0 && masked)
            ccpc_report(c, c->line, 1, "IF/ sans effet : le \"%s\" place apres then: masque l'operateur de la condition", masked);
        else ccpc_report(c, c->line, 1, at < 0 ? "IF/ sans operateur entoure d'espaces : sans effet"
                                          : "IF/ sans guillemets a gauche : sans effet (AVT_017)");
        n->kind = CCPC_N_UNKNOWN;
        n->a = ccpc_template(c, l, p, to);
        return n;
    }
    n->a = ccpc_template(c, l, p + q1 + 1, p + q2);
    rest = ccpc_sub(cond, r, cond.n);
    q1 = ccpc_lindex(rest, '"');
    q2 = ccpc_rindex(rest, '"');
    if (q1 == q2) {
        ccpc_report(c, c->line, 0, "IF/ : guillemets manquants a droite");
        q2 = rest.n;
    }
    n->b = ccpc_template(c, l, p + r + q1 + 1, p + r + q2);
    if (ccpc_has_dynamic(&n->a) || ccpc_has_dynamic(&n->b)) n->flags |= CCPC_GUARD;
    if (l->call >= p) n->flags |= CCPC_HOIST;

    body = then_at + then_len;
    rest = ccpc_sub(param, body, param.n);
    if (ccpc_index(rest, then_len == 6 ? "ALORS:" : "THEN:") < 0) {
        else_at = ccpc_index(rest, "SINON:");
        if (else_at < 0) { else_at = ccpc_index(rest, "ELSE:"); else_len = 5; }
    }
    if ((else_at >= 0 ? else_at : rest.n) > 3) {
        n->body = parse_stmt(c, l, p + body, else_at >= 0 ? p + body + else_at : to);
        check_inline(c, n->body, 0);
    } else {
        n->mode = 1;
    }
    if (else_at >= 0 && rest.n - else_at - else_len > 3) {
        if (n->mode) ccpc_report(c, c->line, 1, "then: vide suivi de else: sur la meme ligne");
        n->orelse = parse_stmt(c, l, p + body + else_at + else_len, to);
        check_inline(c, n->orelse, 1);
    }
    return n;
}

/* --- Une instruction -------------------------------------------------------- */

static ccpc_node *eval_node(ccpc_ctx *c, const ccpc_lexed *l, int from, int to, ccpc_kind kind)
{
    ccpc_node *n = new_node(c, kind, l);
    n->a = ccpc_template(c, l, from, to);
    n->src = n->a.src;
    if (kind == CCPC_N_EVAL) c->u->ndynamic++;
    return n;
}

static ccpc_node *parse_stmt(ccpc_ctx *c, const ccpc_lexed *l, int from, int to)
{
    ccpc_str t = l->text, word, capture = { 0, 0 };
    ccpc_node *n;
    ccpc_tpl w;
    const ccpc_cmd *cmd;
    int end, at = 0, len, p, i;
    unsigned cap = 0;

    from = (int)(ccpc_ltrim(ccpc_sub(t, from, to)).p - t.p);
    if (to - from < 3) return NULL;
    if (l->call == from) return eval_node(c, l, from, to, CCPC_N_CALL);

    end = ccpc_lindex(ccpc_sub(t, from, to), ' ');
    if (t.p[from] == '@' && end >= 0) {
        ccpc_str head = ccpc_sub(t, from, from + end);
        i = ccpc_lindex(head, '#');
        cap = CCPC_SILENT;
        if (i < 0) { i = ccpc_lindex(head, '$'); if (i >= 0) cap |= CCPC_CAPFILE; }
        if (i >= 0) capture = ccpc_sub(head, i + 1, head.n);
        at = end + 1;
        end = ccpc_lindex(ccpc_sub(t, from + at, to), ' ');
        if (end >= 0) end += at;
    }
    end = end < 0 ? to : from + end;
    if (l->call > from && l->call < end) end = l->call;
    if (l->calc > from && l->calc < end) end = l->calc;

    w = ccpc_template(c, l, from + at, end);
    if (ccpc_has_dynamic(&w)) return eval_node(c, l, from, to, CCPC_N_EVAL);
    word = ccpc_sub(t, from, end);
    cmd = ccpc_find_cmd(word, &len);
    if (!cmd) {
        ccpc_report(c, c->line, 0, "commande inconnue : %.*s", word.n > 60 ? 60 : word.n, word.p);
        return eval_node(c, l, from, to, CCPC_N_UNKNOWN);
    }
    p = from + at + len + 1;        /* MID(ligne, CommPosition + Len(cmd) + 2) */
    if (p > to) p = to;

    switch (cmd->form) {
    case CCPC_F_COMMENT: return NULL;
    case CCPC_F_ASSIGN:  n = parse_set(c, l, p, to); break;
    case CCPC_F_COND:    n = parse_if(c, l, p, to); break;
    case CCPC_F_LABEL:
        n = new_node(c, CCPC_N_GOTO, l);
        n->a = ccpc_template(c, l, p, to);
        n->name = ccpc_trim(n->a.src);
        break;
    case CCPC_F_FUNC:
        n = new_node(c, CCPC_N_FUNC, l);
        set_params(c, n, ccpc_sub(t, p, to));
        break;
    case CCPC_F_DECLARE: {
        ccpc_str s = ccpc_sub(t, p, to);
        n = new_node(c, CCPC_N_DECLARE, l);
        set_params(c, n, s);
        n->level = 2;
        i = ccpc_index(s, "LEVEL(");
        if (i < 0) { i = ccpc_index(s, "NIVEAU("); if (i >= 0) i++; }
        if (i >= 0) {
            ccpc_str d = ccpc_ltrim(ccpc_sub(s, i + 6, s.n));
            if (d.n && d.p[0] >= '1' && d.p[0] <= '5') n->level = d.p[0] - '0';
        }
        break;
    }
    case CCPC_F_RETURN:
        n = new_node(c, CCPC_N_RETURN, l);
        n->a = ccpc_template(c, l, p, to);
        break;
    case CCPC_F_STOP:    n = new_node(c, CCPC_N_STOP, l); break;
    case CCPC_F_EXE: {
        ccpc_str s = ccpc_sub(t, p, to);
        n = new_node(c, CCPC_N_EXE, l);
        n->mode = CCPC_EXE_TAIL;
        i = ccpc_lindex(s, '&');
        if (i >= 0 && ccpc_index_exact(s, "& ") == i) { n->mode = CCPC_EXE_RETURN; p += i + 2; }
        else if (i >= 0 && ccpc_index_exact(s, "&+ ") == i) { n->mode = CCPC_EXE_THREAD; p += i + 3; }
        n->a = ccpc_template(c, l, p, to);
        break;
    }
    case CCPC_F_CREATE:  n = new_node(c, CCPC_N_CREATE, l); break;
    case CCPC_F_GUIBLOCK: {
        /* TEXTBOX/ /FOCUS x, LISTBOX/ /SELECTED_INDEX x... n'ouvrent pas de bloc */
        ccpc_str s = ccpc_ltrim(ccpc_sub(t, p, to));
        int opens = !s.n || s.p[0] != '/' || ccpc_index(s, "/MODIF") == 0;
        n = new_node(c, opens ? CCPC_N_GUIBLOCK : CCPC_N_CMD, l);
        n->a = ccpc_template(c, l, p, to);
        break;
    }
    case CCPC_F_PROP:    n = new_node(c, CCPC_N_PROP, l); n->a = ccpc_template(c, l, p, to); break;
    default:             n = new_node(c, CCPC_N_CMD, l); n->a = ccpc_template(c, l, p, to); break;
    }
    if (n->kind == CCPC_N_EVAL) c->u->ndynamic++;
    n->cmd = cmd;
    n->src = ccpc_sub(t, from, to);
    n->capture = capture;
    n->flags |= cap;
    return n;
}

/* --- Blocs ------------------------------------------------------------------- */

enum { END_NONE, END_IF, END_FUNC, END_OTHER = 100 };   /* END_OTHER + index = bloc GUI */

/* Meme ordre de tests que FIN/ (CpcdosCP.bas:9480-9570) */
static int end_type(ccpc_str s)
{
    static const struct { const char *word; int index; } gui[] = {
        { "FENETRE", 29 }, { "WINDOW", 29 }, { "BOUTON", 34 }, { "BUTTON", 34 },
        { "IMAGEBOX", 31 }, { "PICTUREBOX", 31 }, { "TEXTEBLOC", 20 }, { "TEXTBLOCK", 20 },
        { "TEXTEBOX", 41 }, { "TEXTBOX", 41 }, { "BARREPROGRESSION", 44 }, { "PROGRESSBAR", 44 },
        { "CHECKBOX", 46 }, { "EXPLORER", 50 }, { "LISTBOX", 51 }
    };
    size_t i;
    s = ccpc_trim(s);
    if (s.n == 2 && (ccpc_index(s, "SI") == 0 || ccpc_index(s, "IF") == 0)) return END_IF;
    if (ccpc_index(s, "FONCTION") >= 0 || ccpc_index(s, "FUNCTION") >= 0) return END_FUNC;
    for (i = 0; i < sizeof gui / sizeof *gui; i++)
        if (ccpc_index(s, gui[i].word) >= 0) return END_OTHER + gui[i].index;
    return END_NONE;
}

struct frame { int type, line; struct frame *up; };

typedef struct { int next; int pending; int is_else; } cursor;

static ccpc_node *parse_block(ccpc_ctx *c, cursor *cur, struct frame *f)
{
    ccpc_node *first = NULL, **tail = &first, *n;
    struct frame in;

    while (cur->next < c->u->nlines) {
        const ccpc_line *ln = &c->u->lines[cur->next];
        ccpc_lexed l;
        ccpc_str t = ln->text;
        c->line = ++cur->next;
        if (ln->ignored) continue;

        if (ccpc_index(t, "SINON:") == 0 || ccpc_index(t, "ELSE:") == 0) {
            if (f && f->type == END_IF) { cur->is_else = 1; return first; }
            ccpc_report(c, c->line, 1, "else: hors d'un IF/");
            continue;
        }
        if (t.p[0] == ':' && ccpc_rindex(t, ':') > 0) {
            n = ccpc_alloc(c, sizeof *n);
            n->kind = CCPC_N_LABEL;
            n->line = c->line;
            n->name = ccpc_sub(t, 1, ccpc_rindex(t, ':'));
            *tail = n;
            tail = &n->next;
            continue;
        }
        if (ccpc_index_exact(t, "\xef\xbb\xbf") >= 0) {
            ccpc_report(c, c->line, 1, "BOM UTF-8 : la ligne n'est pas executee (AVT_079)");
            continue;
        }
        l = ccpc_lex_line(t);
        n = parse_stmt(c, &l, 0, l.text.n);
        if (!n) continue;
        c->u->nstmts++;

        if (n->cmd && n->cmd->form == CCPC_F_END) {
            int type = end_type(n->a.src);
            struct frame *g = f;
            while (g && g->type != type) g = g->up;
            if (type != END_NONE && g) {
                if (g != f)
                    ccpc_report(c, c->line, 1, "bloc ouvert ligne %d non ferme avant ce END/", f->line);
                cur->pending = g == f ? 0 : type;
                return first;
            }
            ccpc_report(c, c->line, 1, "END/ sans bloc correspondant");
        }
        *tail = n;
        tail = &n->next;

        in.up = f;
        in.line = c->line;
        if (n->kind == CCPC_N_IF && n->mode) {
            in.type = END_IF;
            n->body = parse_block(c, cur, &in);
            if (cur->is_else) {
                ccpc_node **e = &n->orelse;
                cur->is_else = 0;
                while (*e) e = &(*e)->next;
                *e = parse_block(c, cur, &in);
                while (cur->is_else) {
                    cur->is_else = 0;
                    ccpc_report(c, c->line, 1, "deuxieme else: dans le meme IF/");
                    while (*e) e = &(*e)->next;
                    *e = parse_block(c, cur, &in);
                }
            }
        } else if (n->kind == CCPC_N_FUNC || n->kind == CCPC_N_GUIBLOCK) {
            in.type = n->kind == CCPC_N_FUNC ? END_FUNC : END_OTHER + n->cmd->index;
            n->body = parse_block(c, cur, &in);
        } else {
            continue;
        }
        if (cur->pending) {
            /* Un END/ d'un bloc englobant a ferme celui-ci : on remonte */
            if (f && f->type == cur->pending) cur->pending = 0;
            return first;
        }
    }
    if (f && !cur->pending) {
        ccpc_report(c, f->line, 1, "bloc non ferme en fin de fichier");
    }
    return first;
}

/* --- Labels et GOTO/ ---------------------------------------------------------- */

int ccpc_find_label(const ccpc_unit *u, ccpc_str label)
{
    char key[80];
    int i;
    label = ccpc_trim(label);
    if (label.n < 1 || label.n > (int)sizeof key - 3) return 0;
    key[0] = ':';
    memcpy(key + 1, label.p, (size_t)label.n);
    key[label.n + 1] = ':';
    key[label.n + 2] = 0;
    /* Toutes les lignes comptent, commentaires compris */
    for (i = 0; i < u->nlines; i++)
        if (ccpc_index(u->lines[i].text, key) >= 0) return i + 1;
    return 0;
}

static void check_gotos(ccpc_ctx *c, const ccpc_node *n, int depth)
{
    for (; n; n = n->next) {
        if (n->kind == CCPC_N_GOTO && !ccpc_has_dynamic(&n->a)) {
            if (!ccpc_find_label(c->u, n->name))
                ccpc_report(c, n->line, 1, "label introuvable : %.*s", n->name.n > 64 ? 64 : n->name.n, n->name.p);
            else if (depth)
                ccpc_report(c, n->line, 0, "GOTO/ dans un IF/ multiligne : arret du noyau a la 65e sortie");
        }
        check_gotos(c, n->body, depth + (n->kind == CCPC_N_IF && n->mode));
        check_gotos(c, n->orelse, depth + (n->kind == CCPC_N_IF && n->mode));
    }
}

ccpc_unit *ccpc_parse(const char *file, const char *buf, size_t len)
{
    ccpc_arena *arena = ccpc_arena_new();
    ccpc_ctx *c = calloc(1, sizeof *c);
    ccpc_unit *u;
    ccpc_str s;
    cursor cur = { 0, 0, 0 };

    if (!arena || !c) { ccpc_arena_free(arena); free(c); return NULL; }
    c->arena = arena;
    if (setjmp(c->oom)) { ccpc_arena_free(c->arena); free(c); return NULL; }
    c->u = u = ccpc_alloc(c, sizeof *u);
    u->file = file;
    u->arena = arena;
    c->last_diag = &u->diags;
    s.p = buf;
    s.n = (int)len;
    ccpc_split_lines(c, s);
    u->body = parse_block(c, &cur, NULL);
    check_gotos(c, u->body, 0);
    free(c);
    return u;
}

void ccpc_free(ccpc_unit *u) { if (u) ccpc_arena_free(u->arena); }
