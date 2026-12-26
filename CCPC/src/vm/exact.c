/* Moteur exact : portage de CpcdosCP_SHELL et de la boucle d'EXE/.
 *
 * C'est la reference du projet. Il traite du texte, ligne par ligne, dans le
 * meme ordre que l'interpreteur (CpcdosCP.bas:236-900 et 12560-14340). */
#include "vm.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

static ccpc_str S(const char *p, int n) { ccpc_str s; s.p = p; s.n = n; return s; }
static ccpc_str B(const ccpvm_buf *b) { return S(b->p, b->n); }
static ccpc_str Z(const char *p) { return S(p, (int)strlen(p)); }

static ccpc_str lspace(ccpc_str s, char c)
{
    while (s.n && s.p[0] == c) { s.p++; s.n--; }
    return s;
}
static ccpc_str rspace(ccpc_str s, char c)
{
    while (s.n && s.p[s.n - 1] == c) s.n--;
    return s;
}
static int equal(ccpc_str a, const char *w)
{
    return a.n == (int)strlen(w) && !ccpc_index(a, w);
}
static int eqz(const ccpvm_buf *b, const char *w)
{
    int n = (int)strlen(w);
    return b->n == n && !memcmp(b->p, w, (size_t)n);
}

/* --- Trace ----------------------------------------------------------------- */

void trace_line(ccpvm *vm, frame *f, int lineno, ccpc_str text)
{
    char num[16];
    if (vm->trace != 1 || !vm->host.trace) return;
    sprintf(num, "%d", lineno);
    vm->host.trace(vm->host.user, 'L', f->c->path, (int)strlen(f->c->path), num, (int)strlen(num), text.p, text.n);
}

void trace_cmd(ccpvm *vm, const char *cmd, int level, const char *line, int n)
{
    char num[16], low[32];
    int i;
    if (vm->trace != 1 || !vm->host.trace) return;
    for (i = 0; cmd[i] && i < 31; i++) low[i] = cmd[i] >= 'A' && cmd[i] <= 'Z' ? (char)(cmd[i] + 32) : cmd[i];
    low[i] = 0;
    sprintf(num, "%d", level);
    vm->host.trace(vm->host.user, 'C', low, i, num, (int)strlen(num), line, n);
}

void trace_ret(ccpvm *vm, const ccpvm_buf *ret)
{
    if (vm->trace == 1 && vm->host.trace && ret->n)
        vm->host.trace(vm->host.user, 'R', ret->p, ret->n, "", 0, "", 0);
}

static void do_set(ccpvm *vm, frame *f, ccpc_str name, const char *val, int n, int level);

/* --- Hote ------------------------------------------------------------------ */

static ccpvm_call origin(const frame *f, unsigned flags)
{
    ccpvm_call o;
    o.key = &f->sc->key;
    o.level = f->cur;
    o.flags = flags;
    o.run = f->run;
    return o;
}

void message(ccpvm *vm, const char *code, ccpc_str text)
{
    if (vm->host.message) vm->host.message(vm->host.user, code, text.p ? text.p : "", text.n);
}

/* --- Variables --------------------------------------------------------------- */

rstr *read_var(ccpvm *vm, const char *name, int n, int level, const ccpvm_key *k)
{
    ccpvm_buf t = { 0, 0, 0 }, out = { 0, 0, 0 };
    rstr *v = NULL;
    int i;
    if (n < 4 || ccpc_index(S(name, 4), "CPC.")) return read_plain(vm, name, n, level, k);
    if (!vm->host.kernel_var || !ccpvm_puts(&t, name, n)) return NULL;
    for (i = 0; i < t.n; i++) t.p[i] = (char)ccpc_upper(t.p[i]);
    if (vm->host.kernel_var(vm->host.user, t.p, k, &out)) v = rs_new(out.p ? out.p : "", out.n);
    free(out.p);
    free(t.p);
    return v;
}

rstr *read_plain(ccpvm *vm, const char *name, int n, int level, const ccpvm_key *k)
{
    ccpc_str s = S(name, n);
    int a = ccpc_lindex(s, '['), b, len;
    ccpvm_buf t = { 0, 0, 0 };
    char num[32];
    rstr *v = NULL;
    sym *y;
    if (n > 5 && !ccpc_index(ccpc_sub(s, 0, 5), "_EXE_")) {
        scope *sc = scope_of(vm, k);
        if (sc && sc->path) need_exe_vars(vm, sc);
    }
    if (a >= 0) {
        ccpc_str in;
        b = ccpc_rindex(s, ']');
        if (b <= a) return NULL;
        in = ccpc_sub(s, a + 1, b);
        len = ccpvm_str(ccpvm_val(in.p, in.n), num);
        if (len != in.n || memcmp(num, in.p, (size_t)len)) {
            rstr *idx = read_var(vm, in.p, in.n, level, k);
            if (!idx) return NULL;
            ccpvm_puts(&t, name, a + 1);
            ccpvm_puts(&t, idx->p, idx->n);
            if (!ccpvm_puts(&t, name + b, n - b)) vm->oom = 1;
            rs_free(idx);
            name = t.p;
            n = t.n;
        }
    }
    y = vm->oom ? NULL : vars_sym(&vm->v, name, n);
    if (y) v = vars_get(y, level, k);
    free(t.p);
    return v ? rs_ref(v) : NULL;
}

void set_value(ccpvm *vm, frame *f, sym *y, rstr *v, int level)
{
    int at;
    if (!y || !v) { vm->oom = 1; rs_free(v); return; }
    if (f->sc->path && y->n > 5 && !memcmp(y->p, "_EXE_", 5)) need_exe_vars(vm, f->sc);
    at = vars_set(y, rs_ref(v), level, f->sc);
    if (!at) vm->oom = 1;
    if (vm->trace && vm->host.trace) {
        char num[16];
        sprintf(num, "%d", at);
        vm->host.trace(vm->host.user, 'V', num, (int)strlen(num), y->p, y->n, v->p, v->n);
    }
    rs_free(v);
}

static void set_var(ccpvm *vm, frame *f, const char *name, int n, const char *val, int vn, int level)
{
    set_value(vm, f, vars_sym(&vm->v, name, n), rs_new(val, vn), level);
}

void step_var(ccpvm *vm, frame *f, sym *y, int by)
{
    /* Toujours lu et ecrit au niveau 2, quel que soit le niveau courant */
    rstr *v;
    char num[32];
    int n;
    if (!vm->trace && y->p[0] != '_' && vars_step(y, &f->sc->key, by)) return;
    v = vars_get(y, 2, &f->sc->key);
    n = ccpvm_str((v ? ccpvm_val(v->p, v->n) : 0) + by, num);
    set_value(vm, f, y, rs_new(num, n), 2);
}

/* CCP_Rempl_VAR. Renvoie 0 si une variable est introuvable. Indices a partir
 * de 1 comme l'original : la reprise apres un remplacement saute un caractere,
 * ce qui se voit quand la valeur est vide ou finit par \ */
static int subst(ccpvm *vm, ccpvm_buf *b, int level, const ccpvm_key *key)
{
    static const char *const words[] = { "\\#REFORMAT-VAR", "\\#VAR-REFORMAT", "\\#REFORMATER-VAR", "\\#VAR-REFORMATER" };
    int start = 0, end = 0, open = 0, slash = 0, again = 0, i;
    for (i = 0; i < 4; i++) {
        int at = ccpc_index(B(b), words[i]);
        if (at >= 5) { again = 1; b->n = at; b->p[at] = 0; break; }
    }
    while (b->n - start > 0) {
        int c, pos;
        if (!open) {
            pos = ++start;
        } else {
            pos = ++end;
            if (b->n + 2 - end < 1) break;
        }
        c = pos >= 1 && pos <= b->n ? (unsigned char)b->p[pos - 1] : 0;
        if (c == ' ' && open) { c = 0; open = 0; end = start; }
        if (c == '\\') slash = 2;
        if (c == '%') {
            if (slash == 1) {
                /* Ligne commencant par %...\% : MID( , 1, -1) y rend toute la
                 * chaine et le noyau la double sans fin ; ici, elle est refusee */
                if (start < 2) return 0;
                if (start <= b->n) ccpvm_splice(b, start - 2, 2, "%", 1);
                open = 0;
                start--;
                end = start;
                slash = 0;
            } else {
                slash = 0;
                if (!open) {
                    end = start;
                    open = 1;
                } else {
                    open = 0;
                    if (start == end - 1) {
                        start++;
                    } else {
                        rstr *v = read_var(vm, b->p + start, end - start - 1, level, key);
                        if (!v) return 0;
                        if (v->n == 6 && !memcmp(v->p, "\\#NULL", 6)) ccpvm_splice(b, start - 1, end - start + 1, "", 0);
                        else if (!ccpvm_splice(b, start - 1, end - start + 1, v->p, v->n)) vm->oom = 1;
                        rs_free(v);
                        if (again) start = 0;
                        end = 0;
                        if (vm->oom || b->n > MAX_LINE) { vm->oom = 1; return 0; }
                    }
                }
            }
            slash = 0;
        } else {
            if (slash == 1) slash = 0;
            if (slash == 2) slash = 1;
        }
    }
    return 1;
}

static int two_percent(ccpc_str s) { return ccpc_rindex(s, '%') > ccpc_lindex(s, '%'); }

/* --- Commandes ------------------------------------------------------------------ */

static rcode reply(ccpvm *vm, ccpvm_buf *ret, rcode r, const char *text)
{
    if (!ccpvm_assign(ret, text, -1)) vm->oom = 1;
    return r;
}

/* Variable introuvable ou commande inconnue : ERR_009, qui arrete le fichier */
static int missing(ccpvm *vm, frame *f, ccpc_str line)
{
    ccpvm_call o = origin(f, 0);
    return !(vm->host.unknown && vm->host.unknown(vm->host.user, line.p, line.n, &o));
}

static int valid_name(ccpc_str s)
{
    int i;
    for (i = 0; i < s.n; i++) {
        int c = (unsigned char)s.p[i];
        if (!c || c == 35 || c == 36 || c == 38 || c == 40 || c == 41 || (c >= 45 && c <= 57) ||
            (c >= 64 && c <= 95) || (c >= 97 && c <= 122) || c == 126) continue;
        return 0;
    }
    return 1;
}

static ccpc_str name_trim(ccpc_str s) { return rspace(lspace(lspace(s, ' '), '\t'), ' '); }

static int range_of(ccpc_str *name, long *from, long *to)
{
    int skip = 3, at = ccpc_index(*name, " A "), b1 = ccpc_lindex(*name, '['), b2 = ccpc_rindex(*name, ']');
    ccpc_str x, y;
    if (at < 0) { at = ccpc_index(*name, " TO "); skip = 4; }
    if (at < 0) { at = ccpc_index_exact(*name, ".."); skip = 2; }
    if (at < 0) return 0;
    x = ccpc_sub(*name, b1 + 1, at);
    y = ccpc_sub(*name, at + skip, b2);
    /* Affectation d'un double a un INTEGER : arrondi au pair le plus proche */
    *from = (long)ccpvm_val(ccpc_trim(x).p, ccpc_trim(x).n);
    *to = (long)ccpvm_val(ccpc_trim(y).p, ccpc_trim(y).n);
    *name = ccpc_trim(ccpc_sub(*name, 0, b1));
    return 1;
}

static void set_range(ccpvm *vm, frame *f, ccpc_str name, long from, long to, ccpc_str val, int level, int del)
{
    long i = from, step = to > from ? 1 : -1;
    ccpvm_buf t = { 0, 0, 0 };
    if (from == to) return;             /* "tableau d'un element" refuse */
    for (;; i += step) {
        char num[24];
        sprintf(num, "[%ld]", i);
        t.n = 0;
        ccpvm_puts(&t, name.p, name.n);
        if (!ccpvm_puts(&t, num, -1)) { vm->oom = 1; break; }
        if (del) {
            int found = 0;
            sym *y = vars_sym(&vm->v, t.p, t.n);
            if (y) vars_delete(y, level, &f->sc->key, &found);
            if (!found) break;
        } else {
            set_var(vm, f, t.p, t.n, val.p, val.n, level);
        }
        if (i == to || vm->oom) break;
    }
    free(t.p);
}

/* SET/ avec la partie parametre (CpcdosCP.bas:2686-3609) */
static void cmd_set(ccpvm *vm, frame *f, const ccpc_cmd *cmd, ccpc_str line, ccpc_str p, int level, ccpvm_buf *ret)
{
    static const char *const opts[] = { "/S", "/Q", "/ATOUCHE", "/WKEY", "/TOUCHE", "/KEY" };
    int eq = ccpc_lindex(p, '='), i, at, pos[6];
    ccpc_str name, val;
    long from, to;

    for (i = 0; i < 6; i++) pos[i] = ccpc_index(p, opts[i]);
    if (eq >= 0) {
        for (i = 0; i < 6; i++) if (pos[i] >= 0 && pos[i] < eq) { message(vm, "AVT_048", line); return; }
        name = name_trim(ccpc_sub(p, 0, eq));
        val = ccpc_sub(p, eq + 1, p.n);
        if (val.n && val.p[0] == ' ') { val.p++; val.n--; }
        at = ccpc_index(name, " A ") >= 0 || ccpc_index(name, " TO ") >= 0 || ccpc_index_exact(name, "..") >= 0;
        if (!at && !valid_name(name)) { message(vm, "ERR_010", line); return; }
        if (ccpc_lindex(name, '[') >= 0 && ccpc_lindex(name, '[') >= ccpc_lindex(name, ']')) return;
        if (at) {
            range_of(&name, &from, &to);
            set_range(vm, f, name, from, to, val, level, 0);
        } else {
            set_var(vm, f, name.p, name.n, val.p, val.n, level);
        }
        return;
    }
    if (pos[0] < 0 && pos[1] < 0 && pos[2] < 0 && pos[3] < 0 && pos[4] < 0 && pos[5] < 0) {
        int plus = ccpc_index_exact(p, "++");
        at = plus >= 0 ? plus : ccpc_index_exact(p, "--");
        if (at < 0) { message(vm, "AVT_083", line); return; }
        name = name_trim(ccpc_sub(p, 0, at));
        name = rspace(rspace(name, '\r'), '\n');
        if (name.n) {
            /* Niveau 2 : voir step_var */
            rstr *v = read_var(vm, name.p, name.n, 2, &f->sc->key);
            double d = v ? ccpvm_val(v->p, v->n) : 0;
            char num[32];
            int n = ccpvm_str(plus >= 0 ? d + 1 : d - 1, num);
            rs_free(v);
            do_set(vm, f, name, num, n, 2);
        }
        return;
    }
    if (pos[1] >= 0 || pos[2] >= 0 || pos[3] >= 0 || pos[4] >= 0 || pos[5] >= 0) {
        do_syscall(vm, f, cmd, line.p, line.n, 0, ret);                     /* clavier */
        return;
    }
    name = name_trim(ccpc_sub(p, pos[0] + 2, p.n));
    if (range_of(&name, &from, &to)) {
        set_range(vm, f, name, from, to, S("", 0), level, 1);
    } else if (ccpc_lindex(name, ' ') < 0) {
        sym *y = vars_sym(&vm->v, name.p, name.n);
        if (y) vars_delete(y, level, &f->sc->key, &i);
    }
}

/* Equivaut a CpcdosCP_SHELL("SET/ nom = valeur") emis par le noyau lui-meme */
static void do_set(ccpvm *vm, frame *f, ccpc_str name, const char *val, int n, int level)
{
    ccpvm_buf t = { 0, 0, 0 }, ret = { 0, 0, 0 };
    int saved = f->cur;
    ccpvm_puts(&t, "SET/ ", 5);
    ccpvm_puts(&t, name.p, name.n);
    ccpvm_puts(&t, " = ", 3);
    if (!ccpvm_puts(&t, val, n)) vm->oom = 1;
    f->cur = level;
    if (!vm->oom) exact_line(vm, f, B(&t), NULL, &ret);
    f->cur = saved;
    free(t.p);
    free(ret.p);
}

static int all_digits(ccpc_str s)
{
    int i;
    for (i = 0; i < s.n; i++) if (s.p[i] < '0' || s.p[i] > '9') return 0;
    return 1;
}

int ccpvm_compare(ccpc_op op, ccpc_str a, ccpc_str b)
{
    double x, y;
    int i, j;
    if (op != CCPC_OP_CONTAINS && op != CCPC_OP_NCONTAINS &&
        prim_int(a.p, a.n, &i) && prim_int(b.p, b.n, &j)) switch (op) {
    case CCPC_OP_EQ: return i == j;
    case CCPC_OP_NE: return i != j;
    case CCPC_OP_GT: case CCPC_OP_NLE: return i > j;
    case CCPC_OP_LT: case CCPC_OP_NGE: return i < j;
    case CCPC_OP_GE: case CCPC_OP_NLT: return i >= j;
    default: return i <= j;                 /* LE, NGT */
    }
    switch (op) {
    case CCPC_OP_CONTAINS: case CCPC_OP_NCONTAINS:
        i = b.n && b.n <= a.n;                  /* INSTR(x, "") = 0 */
        if (i) for (i = 0; i + b.n <= a.n && memcmp(a.p + i, b.p, (size_t)b.n); i++) ;
        i = b.n && i + b.n <= a.n;
        return op == CCPC_OP_CONTAINS ? i : !i;
    case CCPC_OP_EQ: case CCPC_OP_NE:
        if (all_digits(a) && all_digits(b)) i = ccpvm_val(a.p, a.n) == ccpvm_val(b.p, b.n);
        else i = a.n == b.n && !memcmp(a.p, b.p, (size_t)a.n);
        return op == CCPC_OP_EQ ? i : !i;
    default: break;
    }
    x = ccpvm_val(a.p, a.n);
    y = ccpvm_val(b.p, b.n);
    switch (op) {
    case CCPC_OP_GT: return x > y;
    case CCPC_OP_LT: return x < y;
    case CCPC_OP_GE: return x >= y;
    case CCPC_OP_LE: return x <= y;
    case CCPC_OP_NGT: return !(x > y);
    case CCPC_OP_NLT: return !(x < y);
    case CCPC_OP_NGE: return !(x >= y);
    default: return !(x <= y);
    }
}

static rcode cmd_if(ccpvm *vm, frame *f, ccpc_str p, ccpvm_buf *ret)
{
    static const struct { ccpc_op op; const char *a, *b; int skip; } ops[] = {
        { CCPC_OP_NCONTAINS, " N~= ", " !~= ", 5 }, { CCPC_OP_NLE, " N<= ", " !<= ", 5 },
        { CCPC_OP_NGE, " N>= ", " !>= ", 5 }, { CCPC_OP_NGT, " N> ", " !> ", 4 },
        { CCPC_OP_NLT, " N< ", " !< ", 4 }, { CCPC_OP_CONTAINS, " ~= ", 0, 4 },
        { CCPC_OP_GT, " > ", 0, 3 }, { CCPC_OP_LT, " < ", 0, 3 }, { CCPC_OP_LE, " <= ", 0, 4 },
        { CCPC_OP_GE, " >= ", 0, 4 }, { CCPC_OP_EQ, " = ", " == ", 3 }, { CCPC_OP_NE, " N= ", " != ", 4 }
    };
    int then_at = ccpc_index(p, "ALORS:"), tl = 6, else_at = -1, el = 6, at = -1, q1, q2, yes, i;
    ccpc_str rest, a, b, body, other;
    rcode r;

    if (then_at < 0) { then_at = ccpc_index(p, "THEN:"); tl = 5; }
    if (then_at >= 0 && ccpc_index(ccpc_sub(p, then_at + 1, p.n), tl == 6 ? "ALORS:" : "THEN:") < 0) {
        else_at = ccpc_index(p, "SINON:");
        if (else_at < 0) { else_at = ccpc_index(p, "ELSE:"); el = 5; }
    }
    /* Taille_Condition vaut 3 pour ~=, <= et >= : l'espace qui suit reste, mais
     * les operandes sont ensuite pris entre guillemets, donc sans effet */
    for (i = 0; i < 12; i++) {
        at = ccpc_index_exact(p, ops[i].a);
        if (at < 0 && ops[i].b) at = ccpc_index_exact(p, ops[i].b);
        if (at >= 0 && (then_at < 0 || at < then_at)) break;
        at = -1;
    }
    if (at < 0) return R_NONE;                                  /* AVT_018 */
    a = ccpc_sub(p, 0, at);
    q1 = ccpc_lindex(a, '"');
    q2 = ccpc_rindex(a, '"');
    if (q1 == q2) return R_NONE;                                /* AVT_017 */
    a = ccpc_sub(a, q1 + 1, q2);
    if (then_at < 0) return R_NONE;
    b = ccpc_sub(p, at + ops[i].skip, then_at);
    q1 = ccpc_lindex(b, '"');
    q2 = ccpc_rindex(b, '"');
    b = ccpc_sub(b, q1 + 1, q1 == q2 ? b.n : q2);
    yes = ccpvm_compare(ops[i].op, a, b);
    rest = ccpc_sub(p, then_at + tl, p.n);
    if (yes) {
        body = else_at >= 0 && else_at < then_at + tl ? rest : ccpc_sub(p, then_at + tl, else_at >= 0 ? else_at : p.n);
        if (body.n <= 3) return reply(vm, ret, R_IF_THEN, "SI:ALORS");
        r = exact_line(vm, f, body, NULL, ret);
        if (r == R_GOTO) return r;
    } else if (else_at >= 0) {
        other = ccpc_sub(p, else_at + el, p.n);
        if (other.n > 3) exact_line(vm, f, other, NULL, ret);
    } else {
        if (rest.n > 3) return reply(vm, ret, R_NONE, "SI:FAUX");
        return reply(vm, ret, R_IF_ELSE, "SI:SINON");
    }
    ret->n = 0;                         /* tout autre retour est perdu */
    return R_NONE;
}

void do_syscall(ccpvm *vm, frame *f, const ccpc_cmd *cmd, const char *line, int n, unsigned flags, ccpvm_buf *ret)
{
    ccpvm_call o = origin(f, flags);
    vm->st.syscalls++;
    vm->epoch++;
    if (vm->host.syscall) vm->host.syscall(vm->host.user, vm, cmd, line, n, &o, ret);
}

static rcode cmd_end(ccpvm *vm, ccpc_str p, const ccpc_cmd *cmd, frame *f, ccpc_str line, unsigned flags, ccpvm_buf *ret)
{
    p = name_trim(p);
    if (p.n == 2 && (equal(p, "SI") || equal(p, "IF"))) return reply(vm, ret, R_IF_END, "SI:FIN");
    if (ccpc_index(p, "FONCTION") >= 0 || ccpc_index(p, "FUNCTION") >= 0)
        return reply(vm, ret, R_FUNC_END, "FONCTION:FIN");
    do_syscall(vm, f, cmd, line.p, line.n, flags, ret);
    return classify(ret);
}

int declare(ccpvm *vm, int i, ccpc_str name, int argc, int level, const char *src)
{
    declared *d;
    char *up = malloc((size_t)name.n + 1), *copy = malloc(strlen(src) + 1);
    int k;
    if (!up || !copy) goto fail;
    for (k = 0; k < name.n; k++) up[k] = (char)ccpc_upper(name.p[k]);
    up[name.n] = 0;
    strcpy(copy, src);
    while (vm->ndecl <= i) {
        if (!(vm->ndecl % 32)) {
            d = realloc(vm->decl, (size_t)(vm->ndecl + 32) * sizeof *d);
            if (!d) goto fail;
            vm->decl = d;
        }
        memset(&vm->decl[vm->ndecl++], 0, sizeof *d);
    }
    d = &vm->decl[i];
    free(d->name);
    free(d->src);
    d->name = up;
    d->src = copy;
    d->argc = argc;
    d->level = level;
    vm->epoch++;
    return 1;
fail:
    free(up);
    free(copy);
    vm->oom = 1;
    return 0;
}

static void cmd_declare(ccpvm *vm, frame *f, ccpc_str p)
{
    int open = ccpc_lindex(p, '('), close = ccpc_lindex(p, ')'), i, argc = 0, level = 2, colon;
    ccpc_str name = ccpc_sub(p, 0, open), args = ccpc_sub(p, open + 1, close);
    rstr *src;
    if (open <= 0) return;
    if (args.n) for (argc = 1, i = 0; i < args.n; i++) argc += args.p[i] == ',';
    colon = ccpc_lindex(p, ':');
    for (i = 5; i >= 1; i--) {
        char fr[24], en[24];
        sprintf(fr, "NIVEAU(%d)", i);
        sprintf(en, "LEVEL(%d)", i);
        if (colon < ccpc_index(p, fr) || colon < ccpc_index(p, en)) { level = i == 1 ? 3 : i; break; }
    }
    src = read_var(vm, "_EXE_PATH_", 10, 2, &f->sc->key);
    for (i = 0; i < vm->ndecl; i++) {
        if (!vm->decl[i].name || !equal(name, vm->decl[i].name)) continue;
        /* Le noyau ajoute un doublon quand il y a des arguments, mais la
         * recherche s'arrete toujours a la premiere entree : on l'omet */
        if (argc || vm->decl[i].argc) { rs_free(src); return; }
        break;
    }
    declare(vm, i, name, argc, level, src ? src->p : "");
    rs_free(src);
}

rcode classify(const ccpvm_buf *b)
{
    ccpc_str s = B(b);
    if (!b->n) return R_NONE;
    if (ccpc_index_exact(s, "FIX_NIVEAU") >= 0) return R_LEVEL;
    if (eqz(b, "ERR_009")) return R_STOP;
    if (eqz(b, "ERR_010")) return R_ERROR;
    if (eqz(b, "FONCTION:FIN") || eqz(b, "STOP:FIN")) return R_STOP;
    if (ccpc_index_exact(s, "FONCTION-RETOUR:") >= 0) return R_RETURN;
    if (eqz(b, "&NONRETOUR")) return R_TAIL;
    if (ccpc_index_exact(s, "FONCTION:") >= 0) return R_FUNC;
    if (ccpc_index(s, "ALLER/ ") >= 0) return R_GOTO;
    return R_OTHER;
}

static void gui_open(ccpvm *vm, frame *f)
{
    ccpvm_call o = origin(f, 0);
    if (!f->gui && vm->host.gui_open) f->gui = vm->host.gui_open(vm->host.user, f->caller ? f->caller : o.key, &o);
}

/* Effets d'un retour sur le fichier appelant : objet graphique, niveau et cle */
void after_line(ccpvm *vm, frame *f, ccpc_str line, rcode r, const ccpvm_buf *ret)
{
    int at;
    /* Le noyau cherche "SI:" avant "IUG:" et efface alors le retour */
    if (ret->n > 4 && vm->host.gui && (r == R_OTHER || r == R_GOTO || r == R_FUNC || r == R_LEVEL) &&
        ccpc_index_exact(B(ret), "IUG:") >= 0 && ccpc_index_exact(B(ret), "SI:") < 0) {
        ccpvm_call o = origin(f, 0);
        o.level = f->level;
        gui_open(vm, f);
        vm->epoch++;
        if (vm->host.gui(vm->host.user, f->gui, line.p, line.n, &o, ret) && !f->sc->keep) {
            need_exe_vars(vm, f->sc);
            f->sc->keep = 1;
        }
    }
    if (r == R_OTHER && eqz(ret, "ERR_050")) f->err50 = 1;
    if (r == R_LEVEL && ret->n == 11) f->level = ret->p[10] - '0';
    if (r == R_OTHER && (at = ccpc_index_exact(B(ret), "SWITCH:OS_ID=")) >= 0 && vm->host.os_id) {
        int os = vm->host.os_id(vm->host.user, ret->p + at + 13);
        if (os >= 0) {
            ccpvm_key k = f->sc->key;
            scope *s;
            k.os = (unsigned)os;
            k.tid = 0;
            s = scope_new(&k);
            if (!s) { vm->oom = 1; return; }
            s->keep = 1;
            scope_release(f->sc);
            f->sc = s;
        }
    }
}

/* --- Une ligne --------------------------------------------------------------------- */

static int bad_prefix(ccpc_str line, int at, ccpc_str *into, int *file)
{
    /* CCP_Verifier_Syntaxe : 0 correct, 1 erreur. at = position de l'espace, 1.. */
    ccpc_str h = ccpc_sub(line, 0, at);
    int hash = ccpc_lindex(h, '#'), dollar = ccpc_lindex(h, '$'), i, end, arrob = ccpc_lindex(h, '@');
    *file = 0;
    if (at < 2) return 0;
    for (i = 0; i < h.n; i++) {
        int c = ccpc_upper((unsigned char)h.p[i]);
        if (strchr("\t\n\r #$./:\\@", c) || c == 209 || c == 211 || c >= 254) continue;
        /* Les codes sont testes dans l'ordre croissant ; le @ (64) est vu avant
         * les lettres et rend alors la main pour @# et @$ */
        if (arrob >= 0 && (hash >= 0 || dollar >= 0) && c > 64) continue;
        return 1;
    }
    if (arrob >= 0 && hash >= 0) {
        if (ccpc_lindex(h, ':') >= 0 || ccpc_lindex(h, '\\') >= 0 || ccpc_lindex(h, '/') >= 0) return 1;
        end = ccpc_lindex(line, ' ');
        *into = ccpc_sub(line, hash + 1, end);
        return 0;
    }
    if (arrob >= 0 && dollar >= 0) {
        end = ccpc_lindex(line, ' ');
        *into = ccpc_sub(line, dollar + 1, end);
        *file = 1;
        return 0;
    }
    return ccpc_lindex(h, ':') >= 0 || ccpc_lindex(h, '\\') >= 0 || ccpc_lindex(h, '/') >= 0 || ccpc_lindex(h, '.') >= 0;
}

int line_is_comment(ccpc_str s)
{
    if (s.n >= 4 && !ccpc_index(ccpc_sub(s, 0, 4), "REM/")) return 1;
    if (s.n >= 3 && s.p[0] == '/' && s.p[1] == '/' && strchr(" \t/", s.p[2])) return 1;
    return s.n >= 2 && s.p[0] == '\'' && (s.p[1] == ' ' || s.p[1] == '\'');
}

int level_option(ccpc_str p)
{
    int i;
    if ((ccpc_index(p, "/SET.") < 0 && ccpc_index(p, "/FIX.") < 0) ||
        (ccpc_index(p, ".LEVEL") < 0 && ccpc_index(p, ".NIVEAU") < 0)) return 0;
    for (i = 1; i <= 5; i++) {
        char w[16];
        sprintf(w, " = %d", i);
        if (ccpc_index_exact(p, w) >= 0) return i;
    }
    return 0;
}

rcode exact_line(ccpvm *vm, frame *f, ccpc_str line, const rstr *called, ccpvm_buf *ret)
{
    ccpvm_buf b = { 0, 0, 0 };
    ccpc_str t, word, p, orig, into = { 0, 0 };
    const ccpc_cmd *cmd;
    unsigned flags = 0;
    int i, end, len, comm = 0, file = 0, colons, level = f->cur, no_var;
    rcode r = R_NONE;

    ret->n = 0;
    line = lspace(lspace(line, ' '), '\t');
    if (line.n < 3 || line_is_comment(line)) return R_NONE;
    if (!ccpvm_puts(&b, line.p, line.n)) { vm->oom = 1; return R_NONE; }
    vm->st.exact++;
    t = B(&b);
    if (ccpc_index_exact(t, "\xef\xbb\xbf") >= 0 || ccpc_index_exact(t, "\xfe\xff") >= 0 ||
        ccpc_index_exact(t, "\xff\xfe") >= 0) goto done;

    {
        ccpc_lexed l = ccpc_lex_line(t);
        flags = l.flags;
        b.n = l.text.n;
        b.p[b.n] = 0;
        t = B(&b);
        if (l.call >= 0) {
            /* CCP_Function : la valeur remplace /F: et tout ce qui suit */
            int open = ccpc_lindex(t, '('), close = ccpc_lindex(t, ')');
            ccpvm_buf out = { 0, 0, 0 };
            if (!called) call_function(vm, f, ccpc_sub(t, l.call + 3, open), ccpc_sub(t, open + 1, close), NULL, &out);
            b.n = l.call;
            b.p[b.n] = 0;
            if (called ? called->n == 7 && !memcmp(called->p, "ERR_050", 7) : eqz(&out, "ERR_050")) {
                free(out.p);
                r = reply(vm, ret, R_OTHER, "ERR_050");
                goto done;
            }
            if (!ccpvm_puts(&b, called ? called->p : out.p ? out.p : "", called ? called->n : out.n)) vm->oom = 1;
            free(out.p);
            if (b.n >= 4 && !memcmp(b.p, "ERR_", 4)) { ccpvm_assign(ret, b.p, b.n); r = classify(ret); goto done; }
        }
    }
    if (vm->stop || vm->oom) goto done;
    t = B(&b);
    no_var = (flags & CCPC_NO_VAR) || (ccpc_index(t, "/FN:") >= 0 && ccpc_lindex(t, '(') > ccpc_index(t, "/F:") &&
                                       ccpc_lindex(t, ')') > ccpc_lindex(t, '('));
    if (b.n < 3) goto done;
    if (!no_var && two_percent(t) && !subst(vm, &b, level, &f->sc->key)) {
        if (missing(vm, f, line)) r = reply(vm, ret, R_STOP, "ERR_009");
        goto done;
    }
    if (ccpc_index(B(&b), "/C(") >= 0 && !ccpvm_calc(&b)) vm->oom = 1;
    t = B(&b);
    colons = ccpc_rindex(t, ':') > ccpc_lindex(t, ':');
    if (b.n < 3 || vm->oom) goto done;

    end = ccpc_lindex(t, ' ');
    if (t.p[0] == '@') {
        comm = end + 1;
        i = ccpc_lindex(ccpc_sub(t, comm, t.n), ' ');
        end = i < 0 ? -1 : comm + i;
    }
    word = end == 0 ? t : ccpc_sub(t, 0, end < 0 ? t.n : end);
    cmd = ccpc_find_cmd(word, &len);
    if (!cmd) {
        if (!colons && missing(vm, f, line)) r = reply(vm, ret, R_STOP, "ERR_009");
        goto done;
    }
    trace_cmd(vm, ccpc_index(word, cmd->en) >= 0 ? cmd->en : cmd->fr, level, t.p, t.n);
    if (comm && bad_prefix(t, comm, &into, &file)) {
        message(vm, "ERR_010", line);
        r = reply(vm, ret, R_ERROR, "ERR_010");
        goto done;
    }
    file = file || cmd->form == CCPC_F_REST || cmd->form == CCPC_F_GUIBLOCK || cmd->form == CCPC_F_CREATE ||
           cmd->form == CCPC_F_PROP || (cmd->form == CCPC_F_OPTS && !level_option(t));
    if (comm && into.n && !file) {          /* sinon, l'hote s'en charge */
        ccpvm_buf name = { 0, 0, 0 };
        ccpvm_puts(&name, into.p, into.n);
        do_set(vm, f, B(&name), "\\#NULL", 6, level);
        free(name.p);
    }
    p = ccpc_sub(t, comm + len + 1, t.n);
    orig = t;
    switch (cmd->form) {
    case CCPC_F_COMMENT: break;
    case CCPC_F_ASSIGN:  cmd_set(vm, f, cmd, orig, p, level, ret); r = classify(ret); break;
    case CCPC_F_COND:    r = cmd_if(vm, f, p, ret); break;
    case CCPC_F_LABEL:   ccpvm_assign(ret, "ALLER/ ", 7); ccpvm_puts(ret, p.p, p.n); r = R_GOTO; break;
    case CCPC_F_END:     r = cmd_end(vm, p, cmd, f, orig, flags, ret); break;
    case CCPC_F_FUNC:    ccpvm_assign(ret, "FONCTION:", 9); ccpvm_puts(ret, p.p, p.n); r = R_FUNC; break;
    case CCPC_F_DECLARE:
        if (vm->flags & CCPVM_KERNEL) do_syscall(vm, f, cmd, orig.p, orig.n, flags, ret);
        else cmd_declare(vm, f, p);
        break;
    case CCPC_F_STOP:    r = reply(vm, ret, R_STOP, "STOP:FIN"); break;
    case CCPC_F_RETURN:  ccpvm_assign(ret, "FONCTION-RETOUR:", 16); ccpvm_puts(ret, p.p, p.n); r = R_RETURN; break;
    case CCPC_F_EXE:     r = do_exe(vm, f, cmd, orig, p, (flags & CCPC_SAMEID) != 0, ret); break;
    default:
        i = cmd->form == CCPC_F_OPTS ? level_option(p) : 0;
        if (i) {
            char w[16];
            sprintf(w, "FIX_NIVEAU%d", i);
            r = reply(vm, ret, R_LEVEL, w);
            break;
        }
        do_syscall(vm, f, cmd, orig.p, orig.n, flags, ret);
        r = classify(ret);
    }
done:
    free(b.p);
    return r;
}

/* --- EXE/ et fonctions ----------------------------------------------------------------- */

static void enter_scope(ccpvm *vm, frame *f, ccpc_str path)
{
    /* Variables implicites, posees par le noyau au niveau 2 */
    char num[80];
    int cut = ccpc_rindex(path, '\\');
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    if (ccpc_rindex(path, '/') > cut) cut = ccpc_rindex(path, '/');
    do_set(vm, f, Z("_EXE_PATH_"), path.p, path.n, 2);
    do_set(vm, f, Z("_EXE_PATH_DIR_"), path.p, cut < 0 ? 0 : cut, 2);
    sprintf(num, "%u", f->sc->key.pid);
    do_set(vm, f, Z("_EXE_PID_"), num, (int)strlen(num), 2);
    sprintf(num, "%d", vm->host.thread_id ? vm->host.thread_id(vm->host.user) : 0);
    do_set(vm, f, Z("_EXE_TID_"), num, (int)strlen(num), 2);
    /* Sans zero devant les nombres, comme get_Date et get_Heure */
    if (!tm) num[0] = 0;
    else sprintf(num, "%d-%d-%d %d:%d:%d", tm->tm_year + 1900, tm->tm_mon + 1, tm->tm_mday, tm->tm_hour,
                 tm->tm_min, tm->tm_sec);
    do_set(vm, f, Z("_EXE_DATE_"), num, (int)strlen(num), 2);
}

/* Un appel /F: ne pose les _EXE_* que si quelqu'un les lit */
void need_exe_vars(ccpvm *vm, scope *sc)
{
    const ccpc_str *path = sc->path;
    frame f;
    if (!path) return;
    memset(&f, 0, sizeof f);
    f.sc = sc;
    f.level = f.cur = 2;
    sc->path = NULL;
    enter_scope(vm, &f, *path);
}

/* Premiere definition dont la ligne contient le nom, avec autant d'arguments */
static int find_fn(const chunk *c, const char *name, int nargs)
{
    int i;
    for (i = 0; i < c->nfns; i++)
        if (c->fns[i].nparams == nargs && ccpc_index(c->fns[i].line, name) >= 0) return i;
    return -1;
}

/* Arguments lus avec la cle et le niveau de l'appelant (0..24 valeurs) */
static int read_args(ccpvm *vm, frame *up, const ccpvm_key *key, ccpc_str raw, call_site *site, rstr **vals)
{
    int n = 0, percent = two_percent(raw), c;
    if (site) {
        for (; n < site->nargs; n++) {
            sym *y = site->args[n].s;
            rstr *v = site->args[n].k;
            if (!v && y) {
                v = vars_get(y, up->cur, key);
                if (v && rs_traits(v) & (T_PCT | T_META)) v = NULL;
            }
            if (v) {
                vals[n] = rs_ref(v);
            } else {
                ccpvm_buf b = { 0, 0, 0 };
                ccpc_str a = site->args[n].text;
                ccpvm_puts(&b, a.p, a.n);
                vals[n] = b.p && (!percent || subst(vm, &b, up->cur, key)) ? rs_new(b.p, b.n) : rs_new("", 0);
                free(b.p);
            }
        }
        return n;
    }
    while (raw.n && n < 24) {
        ccpvm_buf b = { 0, 0, 0 };
        ccpc_str a;
        c = ccpc_lindex(raw, ',');
        a = lspace(ccpc_sub(raw, 0, c < 0 ? raw.n : c), ' ');
        ccpvm_puts(&b, a.p, a.n);
        vals[n++] = b.p && (!percent || subst(vm, &b, up->cur, key)) ? rs_new(b.p, b.n) : rs_new("", 0);
        free(b.p);
        if (c < 0) break;
        raw = ccpc_sub(raw, c + 1, raw.n);
        if (!raw.n && n < 24) vals[n++] = rs_new("", 0);
    }
    return n;
}

/* Corps commun a EXE/ et /F: ; name vide pour un fichier.
 * from : -1, ou nombre de lignes a sauter ; label : point d'entree /L: */
static rcode enter(ccpvm *vm, frame *up, const ccpvm_key *caller, ccpc_str path, const char *name, ccpc_str raw, call_site *site,
                   int same_id, int from, ccpc_str label, ccpvm_buf *ret)
{
    frame f;
    ccpvm_key k = up->sc->key;
    chunk *c = NULL;
    rcode r = R_NONE;
    int fn = -1, i, n = 0;
    call_site *site_new = NULL;
    rstr *vals[24];

    ret->n = 0;
    if (up->sc->depth >= MAX_DEPTH) {
        message(vm, "DEPTH", path);
        vm->stop = 1;
        return R_STOP;
    }
    if (site && site->chunk && site->epoch == vm->epoch) {
        c = site->chunk;
        c->ref++;
        fn = site->fn;
    } else {
        c = chunk_get(vm, path.p, path.n);
        site_new = site;
    }
    vm->st.calls++;
    if (*name) n = read_args(vm, up, caller, raw, site, vals);
    if (site_new || !site) {
        if (c && *name) fn = find_fn(c, name, n);
        if (site) {
            chunk_release(site->chunk);
            site->chunk = c;
            if (c) c->ref++;
            site->fn = fn;
            site->src = path;
            site->epoch = vm->epoch;
        }
    }
    if (!c) { message(vm, "ERR_015", path); goto out; }
    f.run = up->run;
    f.c = c;
    f.level = f.cur = 2;
    f.first = f.err50 = 0;
    f.caller = &up->sc->key;
    f.gui = NULL;
    if (same_id) {
        f.sc = up->sc;
        f.sc->ref++;
    } else {
        k.tid = tid_new(vm);
        f.sc = scope_new(&k);
        if (!f.sc) { vm->oom = 1; chunk_release(c); goto out; }
        f.sc->depth = up->sc->depth + 1;
        f.sc->slot = &vm->tids[k.tid];
        *f.sc->slot = f.sc;
    }
    if (*name && !same_id && vm->trace != 1) f.sc->path = &path;
    else enter_scope(vm, &f, path);
    if (*name ? fn >= 0 && c->fns[fn].gui : c->gui) gui_open(vm, &f);
    if (!*name) {
        i = label.n ? ccpc_find_label(c->u, label) : from > 0 ? from : 0;
        if (!label.n || i > 0) r = run_chunk(vm, &f, i, ret);
        else message(vm, "ERR_013", label);
    } else if (fn >= 0) {
        ccpc_str left[24];
        int nleft = 0, j, def;
        /* Les parametres d'une definition examinee puis ecartee restent dans le
         * tableau du noyau et sont poses eux aussi */
        for (def = 0; def <= fn; def++) {
            if (def != fn && ccpc_index(c->fns[def].line, name) < 0) continue;
            for (j = 0; j < c->fns[def].nparams; j++) left[j] = c->fns[def].params[j];
            if (j > nleft) nleft = j;
        }
        f.first = 1;
        for (j = 0; j < nleft; j++) {
            rstr *v = j < n ? vals[j] : NULL;
            int plain, x;
            if (!left[j].n) continue;
            for (x = 0; x < left[j].n; x++) {
                int ch = ccpc_upper(left[j].p[x]);
                if (!((ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_')) break;
            }
            plain = x == left[j].n && vm->trace != 1;
            if (plain && v && !(rs_traits(v) & (T_PCT | T_CALC | T_META)))
                set_value(vm, &f, vars_sym(&vm->v, left[j].p, left[j].n), rs_ref(v), 1);
            else do_set(vm, &f, left[j], v ? v->p : "", v ? v->n : 0, 1);
        }
        r = run_chunk(vm, &f, c->fns[fn].body, ret);
    }
    /* Fonction introuvable, ici ou dans une ligne du fichier : la ligne qui a
     * appele est abandonnee, et EXE/ sans & n'arrete plus l'appelant */
    if (*name && fn < 0) message(vm, "ERR_050", Z(name));
    if ((*name && fn < 0) || (r == R_NONE && f.err50)) r = reply(vm, ret, R_OTHER, "ERR_050");
    if (f.gui && vm->host.gui_close) vm->host.gui_close(vm->host.user, f.gui);
    f.sc->path = NULL;
    scope_release(f.sc);
    chunk_release(c);
out:
    for (i = 0; i < n; i++) rs_free(vals[i]);
    return r;
}

/* La commande que CCP_Function donne au noyau ; la cle designe l'appelant */
static int exe_text(ccpvm_buf *t, ccpc_str src, ccpc_str name, ccpc_str raw, const ccpvm_key *k)
{
    char num[40];
    double key = k->kernel & 15;
    key = key * 16 + (k->os & 15);
    key = key * 256 + (k->user & 255);
    key = key * 256 + (k->pid & 255);
    key = key * 4096 + (k->tid & 4095);
    sprintf(num, ")->%.0f", key);
    ccpvm_puts(t, "EXE/ ", 5);
    ccpvm_puts(t, src.p, src.n);
    ccpvm_puts(t, " /FN:", 5);
    ccpvm_puts(t, name.p, name.n);
    ccpvm_puts(t, "(", 1);
    ccpvm_puts(t, raw.p, raw.n);
    return ccpvm_puts(t, num, -1);
}

/* Fichier qui contient la fonction : premiere entree de la table dont le nom
 * contient celui demande, sinon le fichier courant */
int call_function(ccpvm *vm, frame *f, ccpc_str name, ccpc_str raw, call_site *site, ccpvm_buf *out)
{
    ccpc_str src = S("", 0);
    ccpvm_buf ret = { 0, 0, 0 }, own = { 0, 0, 0 };
    char up[256];
    int i;
    rcode r;
    if (name.n > 255) return 0;
    for (i = 0; i < name.n; i++) up[i] = (char)ccpc_upper(name.p[i]);
    up[name.n] = 0;
    if (site && site->chunk && site->epoch == vm->epoch) {
        src = site->src;
    } else {
        if (f->c) src = Z(f->c->path);
        for (i = 0; i < vm->ndecl; i++)
            if (vm->decl[i].name && strstr(vm->decl[i].name, up)) { src = Z(vm->decl[i].src); break; }
    }
    if (vm->trace == 1) {
        ccpvm_buf t = { 0, 0, 0 };
        if (exe_text(&t, src, name, raw, &f->sc->key)) trace_cmd(vm, "EXE/", f->cur, t.p, t.n);
        free(t.p);
    }
    /* Fonctions du noyau : seulement si elles sont dans la table */
    if (strstr(up, "CPC."))
        for (i = 0; i < vm->ndecl; i++)
            if (vm->decl[i].name && !strcmp(vm->decl[i].name, up)) {
                ccpvm_call o = origin(f, 0);
                if (!ccpvm_puts(&own, raw.p, raw.n)) vm->oom = 1;
                else if (vm->host.kernel_fn) vm->host.kernel_fn(vm->host.user, up, own.p, &o, out);
                free(own.p);
                return 1;
            }
    /* La table peut etre modifiee pendant l'appel : le chemin est copie */
    if (!site) { ccpvm_puts(&own, src.p, src.n); src = B(&own); }
    r = enter(vm, f, &f->sc->key, src, up, raw, site, 0, -1, S("", 0), &ret);
    free(own.p);
    if (r == R_RETURN && ret.n >= 16) {
        free(out->p);
        *out = ret;
        memmove(out->p, out->p + 16, (size_t)(out->n - 16 + 1));    /* FONCTION-RETOUR: */
        out->n -= 16;
        return 1;
    }
    if (r == R_OTHER) { free(out->p); *out = ret; return 1; }       /* ERR_050 */
    free(ret.p);
    return 1;
}

rcode do_exe(ccpvm *vm, frame *f, const ccpc_cmd *cmd, ccpc_str line, ccpc_str p, int same_id, ccpvm_buf *ret)
{
    int amp = ccpc_lindex(p, '&'), back = 0, at, from = -1;
    ccpc_str name = { 0, 0 }, args = { 0, 0 }, label = { 0, 0 };
    ccpvm_buf own = { 0, 0, 0 }, up = { 0, 0, 0 };
    /* La cle de l'appelant vient apres "->", que seul le noyau ajoute : ecrit
     * a la main, EXE/ x /FN:f(%a%) recoit donc des arguments vides */
    static const ccpvm_key nobody = { 0, 0, 0, 0, 0 };
    rcode r = R_NONE;

    if ((vm->delegate && cmd) || ccpc_index(p, "/LLVM ") >= 0 || ccpc_index(p, "/PE ") >= 0 || ccpc_index(p, "/WIN32 ") >= 0 ||
        (amp >= 0 && ccpc_index_exact(p, " &") < 0 && ccpc_index_exact(p, "&+ ") == amp)) {
        /* Programme PE/LLVM, nouveau thread ou ENGINE = LEGACY : au noyau de jouer */
        if (!cmd) return R_REFUSED;
        need_exe_vars(vm, f->sc);
        f->sc->keep = 1;
        do_syscall(vm, f, cmd, line.p, line.n, 0, ret);
        return classify(ret);
    }
    if (amp >= 0) {
        if (ccpc_index_exact(p, " &") >= 0 || ccpc_index_exact(p, "& ") != amp)
            { message(vm, "AVT_053", line); return reply(vm, ret, R_TAIL, "&NONRETOUR"); }
        p = ccpc_sub(p, amp + 2, p.n);
        back = 1;
    }
    at = ccpc_index(p, "/FN:");
    if (at >= 0) {
        ccpc_str rest = ccpc_sub(p, at + 4, p.n);
        int open = ccpc_lindex(rest, '('), close = ccpc_rindex(rest, ')');
        name = ccpc_sub(rest, 0, open < 0 ? 0 : open);
        args = ccpc_sub(rest, open + 1, close);
        p = ccpc_sub(p, 0, at - 1);
    }
    at = ccpc_index(p, "/L:");
    if (at >= 0) {
        label = ccpc_sub(p, at + 3, p.n);
        if (label.n && label.p[0] == '#') {
            from = (int)ccpvm_val(label.p + 1, label.n - 1);
            label.n = 0;
        }
        p = ccpc_sub(p, 0, at - 1);
    }
    if (ccpvm_puts(&own, p.p, p.n) && ccpvm_puts(&up, name.p ? name.p : "", name.n)) {
        for (at = 0; at < up.n; at++) up.p[at] = (char)ccpc_upper(up.p[at]);
        r = enter(vm, f, &nobody, B(&own), up.p, args, NULL, same_id, from, label, ret);
    } else {
        vm->oom = 1;
    }
    free(up.p);
    free(own.p);
    if (r == R_RETURN || r == R_ERROR || r == R_OTHER) return r;    /* traversent les fichiers */
    return back ? reply(vm, ret, R_BACK, "&RETOUR") : reply(vm, ret, R_TAIL, "&NONRETOUR");
}

/* --- Boucle de lecture --------------------------------------------------------------------- */

void yield_now(ccpvm *vm)
{
    vm->since_yield = 0;
    if (vm->host.yield) { vm->epoch++; vm->host.yield(vm->host.user); }
}

int pile_push(pile *s, int state)
{
    if (s->n == s->cap) {
        int cap = s->cap ? s->cap * 2 : 32;
        unsigned char *p = realloc(s->p, (size_t)cap);
        if (!p) return 0;
        s->p = p;
        s->cap = cap;
    }
    s->p[s->n++] = (unsigned char)state;
    return 1;
}

static int starts(ccpc_str s, const char *a, const char *b)
{
    int at = ccpc_index(s, a);
    if (at < 0) at = ccpc_index(s, b);
    return at == 0;
}

int line_is_else(ccpc_str s) { return starts(s, "SINON:", "ELSE:"); }

static int opens_if(ccpc_str s)
{
    /* IF/ ... then: sans commande, dans une branche non executee */
    int at;
    if (!starts(s, "SI/ ", "IF/ ")) return 0;
    at = ccpc_index(s, "ALORS:");
    if (at < 0) at = ccpc_index(s, "THEN:");
    return at >= 0 && s.n - (at + 5) < 3;
}

static int closes_if(ccpc_str s)
{
    return (ccpc_index(s, " SI") >= 0 || ccpc_index(s, " IF") >= 0) && starts(s, "FIN/ ", "END/ ");
}

static int closes_function(ccpc_str s)
{
    int a = ccpc_index(s, " FONCTION"), b = ccpc_index(s, " FUNCTION");
    if (a >= 0 && ccpc_index(s, " FONCTION/") == a) a = -1;
    if (b >= 0 && ccpc_index(s, " FUNCTION/") == b) b = -1;
    return (a >= 0 || b >= 0) && starts(s, "FIN/ ", "END/ ");
}

/* Saut d'une branche non executee : ce que ferait exact_run ligne par ligne */
int skip_block(const ccpc_unit *u, int i, int state)
{
    int skipped = 0;
    for (; i < u->nlines; i++) {
        ccpc_str s = u->lines[i].text;
        if (line_is_comment(s) || !s.n) continue;
        if (opens_if(s)) { skipped++; continue; }
        if (state == 2 && !skipped && line_is_else(s)) return i + 1;
        if (!closes_if(s)) continue;
        if (!skipped) return i;
        skipped--;
    }
    return i;
}

int skip_function(const ccpc_unit *u, int i)
{
    for (; i < u->nlines; i++) if (closes_function(u->lines[i].text)) return i + 1;
    return i;
}

rcode exact_run(ccpvm *vm, frame *f, int from, int in_fn, pile *ifs, ccpvm_buf *ret)
{
    const ccpc_unit *u = f->c->u;
    int exec = 1, skipped = 0, i;
    rcode r = R_NONE;

    for (i = from; i < u->nlines && !vm->stop && !vm->oom; i++) {
        ccpc_str s = u->lines[i].text;
        if (line_is_comment(s) || !s.n) continue;
        if (in_fn && closes_function(s)) { in_fn = 0; continue; }
        if (ifs->n > 0) {
            unsigned char *top = &ifs->p[ifs->n - 1];
            if (*top == 1) {
                if (line_is_else(s)) { exec = 0; *top = 3; continue; }
            } else {
                if (!exec && opens_if(s)) { skipped++; continue; }
                if (*top == 2 && !skipped && line_is_else(s)) { exec = 1; continue; }
            }
            if (!exec) {
                if (!closes_if(s)) continue;
                if (skipped) { skipped--; continue; }
            }
        }
        if (skipped) continue;
        if (in_fn) continue;
        tick(vm);
        f->cur = f->level;
        if (f->first) { f->first = 0; f->cur = 1; }
        trace_line(vm, f, i + 1, s);
        r = exact_line(vm, f, s, NULL, ret);
        trace_ret(vm, ret);
        after_line(vm, f, s, r, ret);
        if (r == R_RETURN || r == R_ERROR) return r;
        if (r == R_STOP || r == R_FUNC_END || r == R_TAIL) break;
        if (r == R_FUNC) {
            in_fn = 1;
        } else if (r == R_GOTO) {
            i = ccpc_find_label(u, ccpc_sub(B(ret), 7, ret->n)) - 1;
            if (i < 0) { message(vm, "ERR_013", ccpc_sub(B(ret), 7, ret->n)); break; }
        } else if (r == R_IF_THEN || r == R_IF_ELSE) {
            if (!pile_push(ifs, r == R_IF_THEN ? 1 : 2)) { vm->oom = 1; break; }
            exec = r == R_IF_THEN;
        } else if (r == R_IF_END) {
            if (ifs->n) ifs->n--;
            exec = 1;
        }
    }
    ret->n = 0;
    return R_NONE;
}
