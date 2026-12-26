/* Machine virtuelle : boucle d'execution, cache des fichiers, API publique. */
#include "vm.h"
#include <stdlib.h>
#include <string.h>

/* --- Fichiers ------------------------------------------------------------------ */

static void chunk_free(chunk *c)
{
    int i, k;
    for (i = 0; i < c->nk; i++) rs_free(c->k[i]);
    for (i = 0; i < c->ncalls; i++) {
        for (k = 0; k < c->calls[i].nargs; k++) rs_free(c->calls[i].args[k].k);
        /* Un site peut designer son propre fichier : voir chunk_drop */
        chunk_release(c->calls[i].chunk);
    }
    ccpc_free(c->u);
    free(c->path); free(c->data); free(c->upper); free(c->code); free(c->line_pc);
    free(c->k); free(c->syms); free(c->calls); free(c->fns);
    free(c);
}

void chunk_release(chunk *c) { if (c && !--c->ref) chunk_free(c); }

/* Sort un fichier du cache. Les sites d'appel tiennent des references, parfois
 * en cycle : on les coupe d'abord. */
static void chunk_drop(ccpvm *vm, chunk *c)
{
    chunk **p;
    int i;
    for (p = &vm->chunks; *p && *p != c; p = &(*p)->next) ;
    if (*p) *p = c->next;
    c->ref++;
    for (i = 0; i < c->ncalls; i++) {
        chunk *d = c->calls[i].chunk;
        c->calls[i].chunk = NULL;
        chunk_release(d);
    }
    vm->epoch++;
    c->ref--;
    chunk_release(c);
}

static int fn_at(const chunk *c, int line)
{
    int i;
    for (i = 0; i < c->nfns; i++) if (line >= c->fns[i].body && line < c->fns[i].end) return i;
    return -1;
}

/* Note ce qui declare des objets graphiques : le fichier ou une de ses fonctions */
static void find_gui(chunk *c, const ccpc_node *n)
{
    for (; n; n = n->next) {
        if (n->kind == CCPC_N_GUIBLOCK || n->kind == CCPC_N_CREATE || n->kind == CCPC_N_PROP) {
            int i = fn_at(c, n->line - 1);
            if (i < 0) c->gui = 1; else c->fns[i].gui = 1;
        }
        find_gui(c, n->body);
        find_gui(c, n->orelse);
    }
}

chunk *chunk_get(ccpvm *vm, const char *path, int n)
{
    chunk *c;
    char *up, *data = NULL;
    size_t len = 0;
    long stamp;
    int i;
    if (n > 0 && path[0] == ' ') { path++; n--; }
    if (n <= 0) return NULL;
    up = malloc((size_t)n + 1);
    if (!up) { vm->oom = 1; return NULL; }
    for (i = 0; i < n; i++) up[i] = (char)ccpc_upper(path[i]);
    up[n] = 0;
    for (c = vm->chunks; c && strcmp(c->path, up); c = c->next) ;
    stamp = vm->host.file_stamp ? vm->host.file_stamp(vm->host.user, up) : 0;
    if (c && stamp && stamp == c->stamp) { free(up); c->ref++; return c; }
    if (!vm->host.read_file || !vm->host.read_file(vm->host.user, up, &data, &len) || !len || len > 0x7fffffff) {
        if (c) chunk_drop(vm, c);
        free(data);
        free(up);
        return NULL;
    }
    if (c && c->len == len && !memcmp(c->data, data, len)) {
        c->stamp = stamp;
        free(data);
        free(up);
        c->ref++;
        return c;
    }
    if (c) chunk_drop(vm, c);
    c = calloc(1, sizeof *c);
    if (!c) { free(data); free(up); vm->oom = 1; return NULL; }
    c->ref = 1;                             /* celle du cache */
    c->path = up;
    c->data = data;
    c->len = len;
    c->stamp = stamp;
    c->u = ccpc_parse(c->path, data, len);
    if (!c->u || !chunk_compile(vm, c)) { vm->oom = 1; chunk_release(c); return NULL; }
    if (vm->host.gui) find_gui(c, c->u->body);
    vm->st.chunks++;
    vm->st.code_bytes += c->ncode;
    c->next = vm->chunks;
    vm->chunks = c;
    vm->epoch++;
    c->ref++;
    return c;
}

/* --- Identites --------------------------------------------------------------------- */

scope *scope_of(ccpvm *vm, const ccpvm_key *k)
{
    scope *s = k->tid < MAX_TID ? vm->tids[k->tid] : NULL;
    return s && s != KEPT && !memcmp(&s->key, k, sizeof *k) ? s : NULL;
}

/* A court de numeros, on reprend ceux des objets graphiques les plus anciens */
unsigned tid_new(ccpvm *vm)
{
    int i;
    for (i = 0; i < 2 * MAX_TID; i++) {
        scope *s;
        if (++vm->next_tid >= MAX_TID) vm->next_tid = FIRST_TID;
        s = vm->tids[vm->next_tid];
        if (!s || (i > MAX_TID && s == KEPT)) break;
    }
    return vm->next_tid;
}

/* --- Execution -------------------------------------------------------------------- */

#define H(p) ((unsigned)(p)[0] | (unsigned)(p)[1] << 8)
#define W(p) (H(p) | H((p) + 2) << 16)

const ccpc_cmd *find_command(unsigned index)
{
#define CMD(index, id, fr, en, form) { index, #id, fr, en, CCPC_F_##form },
    static const ccpc_cmd table[] = {
#include "../compiler/commands.def"
    };
#undef CMD
    size_t i;
    for (i = 0; i < sizeof table / sizeof *table; i++) if ((unsigned)table[i].index == index) return &table[i];
    return NULL;
}

static rcode run_code(ccpvm *vm, frame *f, int from, pile *ifs, ccpvm_buf *ret)
{
    chunk *const c = f->c;
    const unsigned char *const code = c->code, *pc = code + c->line_pc[from];
    rstr *st[64], *called = NULL, *v;
    int sp = 0, line = from, i, n;
    rcode r = R_NONE;

    for (;;) switch (*pc++) {
    case OP_END: goto finish;
    case OP_LINE:
        line = (int)W(pc);
        pc += 4;
        if (vm->stop || vm->oom) goto finish;
        /* else: et le saut des branches ne sont pas des lignes executees */
        if (*pc == OP_ELSE && ifs->n && ifs->p[ifs->n - 1] != 3) break;
        tick(vm);
        f->cur = f->level;
        if (f->first) { f->first = 0; f->cur = 1; }
        if (vm->trace == 1) goto exact;     /* seul le moteur exact trace les lignes */
        break;
    case OP_EVAL: goto exact;
    case OP_CONST:
        st[sp++] = rs_ref(c->k[H(pc)]);
        pc += 2;
        break;
    case OP_VAR:
        v = vars_get(c->syms[H(pc)], f->cur, &f->sc->key);
        if (!v || rs_traits(v) & pc[2]) goto fallback;
        st[sp++] = rs_ref(v);
        pc += 3;
        break;
    case OP_NEED:
        v = vars_get(c->syms[H(pc)], f->cur, &f->sc->key);
        if (!v || rs_traits(v) & pc[2]) goto fallback;
        pc += 3;
        break;
    case OP_VARX: case OP_NEEDX:
        v = c->k[H(pc)];
        v = read_var(vm, v->p, v->n, f->cur, &f->sc->key);
        if (!v) goto fallback;
        if (rs_traits(v) & pc[2]) { rs_free(v); goto fallback; }
        if (pc[-1] == OP_VARX) st[sp++] = v; else rs_free(v);
        pc += 3;
        break;
    case OP_CHECK:
        if (rs_traits(st[sp - 1]) & *pc++) goto fallback;
        break;
    case OP_CONCAT: {
        char *p;
        n = *pc++;
        sp -= n;
        {
            int total = 0;
            for (i = 0; i < n; i++) total += st[sp + i]->n;
            v = total > MAX_LINE ? NULL : rs_alloc(total);
            if (!v) { vm->oom = 1; sp += n; goto finish; }
        }
        for (p = v->p, i = 0; i < n; i++) {
            memcpy(p, st[sp + i]->p, (size_t)st[sp + i]->n);
            p += st[sp + i]->n;
            rs_free(st[sp + i]);
        }
        *p = 0;
        st[sp++] = v;
        break;
    }
    case OP_CALC: {
        ccpvm_buf b = { 0, 0, 0 };
        v = calc_quick(st[sp - 1]);
        if (v) { rs_free(st[sp - 1]); st[sp - 1] = v; break; }
        v = st[sp - 1];
        if (!ccpvm_puts(&b, v->p, v->n) || !ccpvm_calc(&b) || !(v = rs_new(b.p, b.n))) {
            vm->oom = 1;
            free(b.p);
            goto finish;
        }
        free(b.p);
        rs_free(st[sp - 1]);
        st[sp - 1] = v;
        break;
    }
    case OP_CALL: {
        ccpvm_buf out = { 0, 0, 0 };
        call_site *s = &c->calls[H(pc)];
        pc += 2;
        call_function(vm, f, s->name, s->raw, s, &out);
        v = rs_new(out.p ? out.p : "", out.n);
        free(out.p);
        if (!v) { vm->oom = 1; goto finish; }
        if (vm->stop) { rs_free(v); goto finish; }
        st[sp++] = v;
        called = rs_ref(v);
        if (v->n == 7 && !memcmp(v->p, "ERR_050", 7)) goto exact;
        break;
    }
    case OP_EVALV:
        if (st[sp - 1]->n < 3) { ret->n = 0; r = R_NONE; goto line_done; }
        goto exact;
    case OP_LOAD: v = st[*pc++]; st[sp++] = rs_ref(v); break;
    case OP_DROP:
        rs_free(st[--sp]);
        rs_free(called);
        called = NULL;
        break;
    case OP_SET:
        set_value(vm, f, c->syms[H(pc)], st[--sp], f->cur);
        pc += 2;
        break;
    case OP_SETD:
        sp -= 2;
        set_value(vm, f, vars_sym(&vm->v, st[sp]->p, st[sp]->n), st[sp + 1], f->cur);
        rs_free(st[sp]);
        break;
    case OP_INC: step_var(vm, f, c->syms[H(pc)], 1); pc += 2; break;
    case OP_DEC: step_var(vm, f, c->syms[H(pc)], -1); pc += 2; break;
    case OP_JMP:
        while (sp) rs_free(st[--sp]);
        if (called) { rs_free(called); called = NULL; }
        pc = code + W(pc);
        break;
    case OP_JNOT: case OP_IFB: {
        ccpc_str a, b;
        sp -= 2;
        a.p = st[sp]->p; a.n = st[sp]->n;
        b.p = st[sp + 1]->p; b.n = st[sp + 1]->n;
        i = ccpvm_compare((ccpc_op)*pc, a, b);
        rs_free(st[sp]);
        rs_free(st[sp + 1]);
        if (pc[-1] == OP_IFB && !pile_push(ifs, i ? 1 : 2)) { vm->oom = 1; goto finish; }
        pc = i ? pc + 5 : code + W(pc + 1);
        break;
    }
    case OP_ELSE:
        if (!ifs->n || ifs->p[ifs->n - 1] == 3) goto exact;     /* else: orphelin */
        if (ifs->p[ifs->n - 1] == 1) {
            ifs->p[ifs->n - 1] = 3;
            pc = code + W(pc);
        } else {
            pc += 4;
        }
        break;
    case OP_ENDIF: if (ifs->n) ifs->n--; break;
    case OP_FUNC:
        if (ifs->n) goto exact;
        pc = code + W(pc);
        break;
    case OP_LEVEL: f->level = *pc++; break;
    case OP_SYS:
        v = st[--sp];
        ret->n = 0;
        do_syscall(vm, f, find_command(H(pc)), v->p, v->n, 0, ret);
        rs_free(v);
        pc += 3;
        if (!pc[-1] && ret->n) { r = classify(ret); goto line_done; }
        break;
    case OP_RET:
        v = st[--sp];
        ret->n = 0;
        if (!ccpvm_puts(ret, "FONCTION-RETOUR:", 16) || !ccpvm_puts(ret, v->p, v->n)) vm->oom = 1;
        rs_free(v);
        r = R_RETURN;
        goto out;
    case OP_STOP: goto finish;

    fallback:
        vm->st.fallbacks++;
    exact:
        trace_line(vm, f, line + 1, c->u->lines[line].text);
        r = exact_line(vm, f, c->u->lines[line].text, called, ret);
        trace_ret(vm, ret);
    line_done:
        while (sp) rs_free(st[--sp]);
        if (called) { rs_free(called); called = NULL; }
        after_line(vm, f, c->u->lines[line].text, r, ret);
        n = line + 1;
        switch (r) {
        case R_RETURN: case R_ERROR: goto out;
        case R_STOP: case R_FUNC_END: case R_TAIL: goto finish;
        case R_GOTO: {
            ccpc_str l;
            l.p = ret->p + 7;
            l.n = ret->n - 7;
            n = ccpc_find_label(c->u, l);
            if (!n) { message(vm, "ERR_013", l); goto finish; }
            break;
        }
        case R_IF_THEN: case R_IF_ELSE:
            if (!pile_push(ifs, r == R_IF_THEN ? 1 : 2)) { vm->oom = 1; goto finish; }
            if (r == R_IF_ELSE) n = skip_block(c->u, line + 1, 2);
            break;
        case R_IF_END: if (ifs->n) ifs->n--; break;
        case R_FUNC:
            /* Un else: du corps agirait sur la pile : cas laisse au moteur exact */
            if (ifs->n) return exact_run(vm, f, line + 1, 1, ifs, ret);
            n = skip_function(c->u, line + 1);
            break;
        default: break;
        }
        pc = code + c->line_pc[n];
        break;
    }
finish:
    ret->n = 0;
    r = R_NONE;
out:
    while (sp) rs_free(st[--sp]);
    rs_free(called);
    return r;
}

rcode run_chunk(ccpvm *vm, frame *f, int from, ccpvm_buf *ret)
{
    pile ifs = { 0, 0, 0 };
    rcode r = R_NONE;
    if (from > f->c->u->nlines) from = f->c->u->nlines;
    if (f->c->code) r = run_code(vm, f, from, &ifs, ret);
    else r = exact_run(vm, f, from, 0, &ifs, ret);
    free(ifs.p);
    return r;
}

/* --- API --------------------------------------------------------------------------------- */

ccpvm *ccpvm_new(const ccpvm_host *host, unsigned flags)
{
    ccpvm *vm = calloc(1, sizeof *vm);
    if (!vm) return NULL;
    vm->host = *host;
    vm->flags = flags;
    vm->epoch = 1;
    vm->next_tid = FIRST_TID;
    if (!vars_init(&vm->v)) { free(vm); return NULL; }
    return vm;
}

void ccpvm_free(ccpvm *vm)
{
    int i;
    if (!vm) return;
    while (vm->chunks) chunk_drop(vm, vm->chunks);
    for (i = 0; i < vm->ndecl; i++) { free(vm->decl[i].name); free(vm->decl[i].src); }
    free(vm->decl);
    vars_free(&vm->v);
    free(vm);
}

void ccpvm_set_trace(ccpvm *vm, int mode) { vm->trace = mode; }
void ccpvm_set_delegate(ccpvm *vm, int on) { vm->delegate = on; }
int ccpvm_tracing(const ccpvm *vm) { return vm->trace; }
void ccpvm_stop(ccpvm *vm) { vm->stop = 1; }
void ccpvm_get_stats(const ccpvm *vm, ccpvm_stats *out) { *out = vm->st; }

/* Execution demandee par l'hote : reprend l'identite en cours si c'est la meme */
static int root(ccpvm *vm, frame *f, const ccpvm_key *key, int level, void *run)
{
    memset(f, 0, sizeof *f);
    f->run = run;
    f->level = f->cur = level;
    f->sc = scope_of(vm, key);
    if (f->sc) { f->sc->ref++; return 1; }
    f->sc = scope_new(key);
    if (!f->sc) return 0;
    f->sc->keep = 1;                        /* les variables de la console restent */
    return 1;
}

/* Un arret ne vaut que pour l'execution qui l'a provoque */
static int leave(ccpvm *vm, frame *f)
{
    int ok = !vm->oom;
    scope_release(f->sc);
    if (vm->flags & CCPVM_KERNEL) vm->oom = vm->stop = 0;
    return ok;
}

int ccpvm_exec_line(ccpvm *vm, const char *line, int len, const ccpvm_key *key, int level, ccpvm_buf *ret)
{
    frame f;
    ccpc_str s;
    s.p = line;
    s.n = len < 0 ? (int)strlen(line) : len;
    if (!root(vm, &f, key, level, NULL)) return 0;
    exact_line(vm, &f, s, NULL, ret);
    trace_ret(vm, ret);
    return leave(vm, &f);
}

int ccpvm_exe(ccpvm *vm, const char *param, int len, const ccpvm_key *key, int level, int same_id, void *run, ccpvm_buf *ret)
{
    frame f;
    ccpc_str p;
    rcode r;
    p.p = param;
    p.n = len;
    if (!root(vm, &f, key, level, run)) return 0;
    r = do_exe(vm, &f, NULL, p, p, same_id, ret);
    if (vm->oom) message(vm, "OOM", p);
    leave(vm, &f);
    return r != R_REFUSED;
}

int ccpvm_declare(ccpvm *vm, int index, const char *name, int argc, int level, const char *src)
{
    ccpc_str s;
    s.p = name;
    s.n = (int)strlen(name);
    return index > 0 && declare(vm, index - 1, s, argc, level, src);
}

unsigned ccpvm_tid_new(ccpvm *vm, const ccpvm_key *from)
{
    ccpvm_key k = *from;
    scope *up = scope_of(vm, from), *s;
    k.tid = tid_new(vm);
    s = scope_new(&k);
    if (s) {
        s->depth = up ? up->depth + 1 : 0;
        s->slot = &vm->tids[k.tid];
        *s->slot = s;
    }
    return k.tid;
}

void ccpvm_tid_end(ccpvm *vm, unsigned tid, int keep)
{
    scope *s = tid >= FIRST_TID && tid < MAX_TID ? vm->tids[tid] : NULL;
    if (!s || s == KEPT) return;
    if (keep) s->keep = 1;
    scope_release(s);
}

static int length(const char *s, int n) { return n < 0 ? (int)strlen(s) : n; }

int ccpvm_get(ccpvm *vm, const char *name, int len, int level, const ccpvm_key *key, ccpvm_buf *out)
{
    rstr *v = read_plain(vm, name, length(name, len), level, key);
    if (!v) return 0;
    out->n = 0;
    len = ccpvm_puts(out, v->p, v->n);
    rs_free(v);
    return len;
}

int ccpvm_set(ccpvm *vm, const char *name, int len, const char *val, int vlen, int level, const ccpvm_key *key)
{
    scope *sc = scope_of(vm, key), *own = NULL;
    sym *y = vars_sym(&vm->v, name, length(name, len));
    rstr *v = rs_new(val, length(val, vlen));
    if (!sc) {
        sc = own = scope_new(key);
        if (own) own->keep = 1;
    }
    if (!y || !v || !sc) { rs_free(v); scope_release(own); return 0; }
    if (sc->path && y->n > 5 && !memcmp(y->p, "_EXE_", 5)) need_exe_vars(vm, sc);
    level = vars_set(y, v, level, sc);
    scope_release(own);
    return level;
}

int ccpvm_delete(ccpvm *vm, const char *name, int len, int level, const ccpvm_key *key)
{
    sym *y = vars_sym(&vm->v, name, length(name, len));
    int found = 0;
    if (y) vars_delete(y, level, key, &found);
    return found;
}

int ccpvm_level(ccpvm *vm, const char *name, int len, const ccpvm_key *key)
{
    sym *y = vars_sym(&vm->v, name, length(name, len));
    return y ? vars_level(y, key) : 0;
}

int ccpvm_nth(ccpvm *vm, int level, int n, const char **name)
{
    unsigned i;
    sym *s;
    var *x;
    for (i = 0; i < vm->v.size; i++)
        for (s = vm->v.tab[i]; s; s = s->hnext)
            for (x = s->vars; x; x = x->next)
                if (x->level == level && !n--) { *name = s->p; return x->val->n; }
    return -1;
}

int ccpvm_disasm(ccpvm *vm, const char *path, FILE *f)
{
    chunk *c = chunk_get(vm, path, (int)strlen(path));
    if (!c) return 0;
    if (c->code) chunk_disasm(c, f);
    chunk_release(c);
    return 1;
}
