/* Entrees aleatoires sur l'analyse et la VM, a compiler avec -fsanitize=address,undefined.
 *   SEED=n fuzz SECONDES fichier.CPC... */
#include "../src/vm/vm.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

static unsigned long long seed = 88172645463325252ULL;
static unsigned rnd(unsigned n)
{
    seed ^= seed << 13; seed ^= seed >> 7; seed ^= seed << 17;
    return (unsigned)(seed % n);
}

/* --- Hote : tout fichier contient le script teste, arret apres 5 000 lignes --- */
static const char *text;
static size_t text_len;
static int ticks;
static ccpvm *vm;
static int read_file(void *user, const char *path, char **data, size_t *len)
{
    (void)user; (void)path;
    if (!rnd(20)) return 0;
    *data = malloc(text_len ? text_len : 1);
    memcpy(*data, text, text_len);
    *len = text_len;
    return 1;
}
static int kernel_var(void *user, const char *name, const ccpvm_key *key, ccpvm_buf *out)
{
    (void)user; (void)key;
    return rnd(8) ? ccpvm_puts(out, name, -1) : 0;
}
static void yield(void *user) { (void)user; if (++ticks > 200) ccpvm_stop(vm); }
static void syscall(void *user, ccpvm *m, const ccpc_cmd *cmd, const char *line, int len, const ccpvm_call *from,
                    ccpvm_buf *ret)
{
    static const char *const back[] = { "", "", "", "SWITCH:OS_ID=x", "ERR_009", "ALLER/ L", "STOP:FIN",
        "IUG:CREER!", "IUG:X_NOM=A", "IUG:PROP=SI:", "IUG:ALLER/ L" };
    unsigned tid = ccpvm_tid_new(m, from->key);
    ccpvm_key k = *from->key;
    (void)user; (void)cmd;
    /* Comme un script execute par le noyau pour le compte de la VM */
    k.tid = tid;
    ccpvm_set(m, "A", 1, line, len, 2, &k);
    ccpvm_get(m, "_EXE_PATH_", 10, 2, from->key, ret);
    ret->n = 0;
    ccpvm_delete(m, "B", 1, 2, from->key);
    ccpvm_tid_end(m, tid, !rnd(9));
    ccpvm_puts(ret, back[rnd(11)], -1);
}
static void *gui_open(void *user, const ccpvm_key *caller, const ccpvm_call *from)
{
    (void)user;
    if (caller->kernel != from->key->kernel) abort();
    return rnd(9) ? calloc(1, 1) : NULL;
}
static int gui(void *user, void *state, const char *line, int len, const ccpvm_call *from, const ccpvm_buf *ret)
{
    /* Le noyau relance la ligne d'origine, par son interpreteur */
    ccpvm_buf out = { 0, 0, 0 };
    if (state) ++*(char *)state;
    if (!rnd(20)) ccpvm_exec_line(vm, line, len, from->key, from->level, &out);
    free(out.p);
    fwrite(ret->p, 1, (size_t)ret->n, user);
    return (int)rnd(2);
}
static void gui_close(void *user, void *state) { (void)user; free(state); }
static int os_id(void *user, const char *name) { (void)user; return *name; }
static void trace(void *user, char t, const char *a, int na, const char *b, int nb, const char *c, int nc)
{
    fprintf(user, "%c%.*s%.*s%.*s", t, na, a, nb, b, nc, c);
}

static void run(const char *buf, size_t n, FILE *null)
{
    ccpvm_host h;
    ccpvm_key key = { 1, 1, 1, 1, 0 };
    ccpvm_buf ret = { 0, 0, 0 };
    memset(&h, 0, sizeof h);
    h.user = null;
    h.read_file = read_file;
    h.kernel_var = kernel_var;
    h.syscall = syscall;
    h.os_id = os_id;
    h.gui_open = gui_open;
    h.gui = gui;
    h.gui_close = gui_close;
    h.yield = yield;
    h.trace = trace;
    text = buf;
    text_len = n;
    ticks = 0;
    vm = ccpvm_new(&h, (rnd(3) ? 0 : CCPVM_EXACT) | (rnd(2) ? CCPVM_KERNEL : 0));
    ccpvm_set_trace(vm, (int)rnd(3));
    ccpvm_declare(vm, 2, "F", 1, 3, "X");
    ccpvm_exec_line(vm, "EXE/ & X", 8, &key, 2, &ret);
    ccpvm_exe(vm, "X /FN:F(%A%)->1", 15, &key, 2, (int)rnd(2), null, &ret);
    ccpvm_disasm(vm, "X", null);
    ccpvm_free(vm);
    free(ret.p);
}

/* Les raccourcis (entiers, /C( simples) contre l'algorithme complet */
static int check_calc(long runs)
{
    static const int size[] = { 3, 10, 20, 1000, 100000, 999999999 };
    ccpvm_buf a = { 0, 0, 0 }, b = { 0, 0, 0 };
    while (runs--) {
        int k = 2 + (int)rnd(5), max = size[rnd(6)], i;
        char num[24];
        rstr *v, *r;
        ccpvm_assign(&a, rnd(2) ? "SET/ X = /C(" : "/c(", -1);
        for (i = 0; i < k; i++) {
            if (!rnd(6)) ccpvm_puts(&a, " ", 1);
            sprintf(num, rnd(30) ? "%u" : "%03u", rnd((unsigned)max));
            ccpvm_puts(&a, num, -1);
            if (!rnd(6)) ccpvm_puts(&a, " ", 1);
            if (i < k - 1) ccpvm_puts(&a, &"+-*/"[rnd(4)], 1);
        }
        ccpvm_puts(&a, ")", 1);
        ccpvm_assign(&b, a.p, a.n);
        v = rs_new(a.p, a.n);
        ccpvm_calc(&a);
        ccpvm_calc_full(&b);
        r = calc_quick(v);
        if (strcmp(a.p, b.p) || (r && strcmp(r->p, b.p))) {
            printf("calcul : %s donne %s au lieu de %s\n", v->p, a.p, b.p);
            return 0;
        }
        rs_free(v);
        rs_free(r);
    }
    free(a.p);
    free(b.p);
    return 1;
}

int main(int argc, char **argv)
{
    static const char *const bits[] = {
        "\r\n", "\r", "\n", "%", "%%", "\\%", "\"", "/F:", "(", ")", "/C(", ",", " = ", " == ", " !~= ",
        "if/ ", "then:", "else:", "end/ if\r\n", "function/ ", "end/ function\r\n", "window/ ", "window/ /modif ", "create/\r\n", ".title = \"", "set/ ",
        "goto/ ", ":L:", "@#", "@$", " ", "\t", "\\#NO-VAR", "\\#PAUSE", "exe/ & ", "declare/ ", "LEVEL(",
        "//", "'", "++", "%A%", "%B%", "set/ A = ", "set/ B = ", "return/ ", "/F:f(", "function/ f(A)\r\n", "\\#NULL", "[", "]", "[1 TO 9]", "/L:", ".px", "rem/", "\xff"
    };
    long runs = 0;
    time_t stop;
    FILE *null = fopen("/dev/null", "w");
    if (argc < 3 || !null) return 2;
    if (getenv("SEED")) seed += 7919ULL * (unsigned)atoi(getenv("SEED"));
    if (!check_calc(200000)) return 4;
    for (stop = time(NULL) + atoi(argv[1]); time(NULL) < stop; runs++) {
        FILE *f = fopen(argv[2 + rnd((unsigned)argc - 2)], "rb");
        char base[8192], *buf;
        size_t n, i, k;
        ccpc_unit *u;
        if (!f) return 2;
        n = fread(base, 1, sizeof base - 1024, f);
        fclose(f);
        if (!rnd(4)) n = 0;
        else if (n) { i = rnd((unsigned)n); n -= i; memmove(base, base + i, n); n = rnd((unsigned)n + 1); }
        for (k = 1 + rnd(40); k--; ) {
            const char *w = bits[rnd(sizeof bits / sizeof *bits)];
            size_t len = strlen(w);
            if (n + len >= sizeof base) break;
            i = rnd((unsigned)n + 1);
            memmove(base + i + len, base + i, n - i);
            memcpy(base + i, w, len);
            n += len;
        }
        buf = malloc(n ? n : 1);        /* taille exacte : tout depassement est vu */
        memcpy(buf, base, n);
        u = ccpc_parse("fuzz", buf, n);
        if (!u) return 3;
        ccpc_dump(u, null);
        ccpc_free(u);
        run(buf, n, null);
        free(buf);
    }
    printf("fuzz : %ld entrees, aucune erreur\n", runs);
    return 0;
}
