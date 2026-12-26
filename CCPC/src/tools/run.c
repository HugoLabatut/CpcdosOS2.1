/* ccpc run : execute un script sur ce PC, commandes du noyau simulees. */
#include "ccpvm.h"
#include "../compiler/internal.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

typedef struct {
    const char *root;
    struct { const char *from, *to; } map[16];
    const char *defs[64];
    int nmap, ndefs, quiet;
    FILE *trace, *effects;
} host;

static int same_n(const char *a, const char *b, size_t n)
{
    while (n && toupper((unsigned char)*a) == toupper((unsigned char)*b)) { a++; b++; n--; }
    return !n;
}

static void resolve(const host *h, const char *path, char *out, size_t size)
{
    int i;
    for (i = 0; i < h->nmap; i++) {
        size_t n = strlen(h->map[i].from);
        if (strlen(path) >= n && same_n(path, h->map[i].from, n)) {
            snprintf(out, size, "%s/%s", h->map[i].to, path + n);
            break;
        }
    }
    if (i == h->nmap) snprintf(out, size, "%s/%s", h->root, path);
    for (; *out; out++) if (*out == '\\') *out = '/';
}

static int read_file(void *user, const char *path, char **data, size_t *len)
{
    char full[1024];
    FILE *f;
    long n;
    resolve(user, path, full, sizeof full);
    f = fopen(full, "rb");
    if (!f) return 0;
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    rewind(f);
    *data = n >= 0 ? malloc((size_t)n + 1) : NULL;
    if (*data) *len = fread(*data, 1, (size_t)n, f);
    fclose(f);
    return *data != NULL;
}

static long file_stamp(void *user, const char *path)
{
    char full[1024];
    struct stat st;
    resolve(user, path, full, sizeof full);
    return stat(full, &st) ? 0 : (long)(st.st_mtime ^ ((long)st.st_size << 8)) | 1;
}

static int kernel_var(void *user, const char *name, const ccpvm_key *key, ccpvm_buf *out)
{
    const host *h = user;
    char num[32];
    int i;
    (void)key;
    for (i = h->ndefs; i-- > 0;) {
        size_t n = strcspn(h->defs[i], "=");
        if (strlen(name) == n && same_n(name, h->defs[i], n)) return ccpvm_puts(out, h->defs[i] + n + !!h->defs[i][n], -1);
    }
    if (!strcmp(name, "CPC.CRLF")) return ccpvm_puts(out, "\r\n", 2);
    if (!strcmp(name, "CPC.CR")) return ccpvm_puts(out, "\r", 1);
    if (!strcmp(name, "CPC.LF")) return ccpvm_puts(out, "\n", 1);
    if (!strcmp(name, "CPC.REP.KRNL")) return ccpvm_puts(out, "KRNL", 4);
    if (!strcmp(name, "CPC.REP.KRNL.INIT")) return ccpvm_puts(out, "KRNL\\INIT", 9);
    if (!strcmp(name, "CPC.SCR.X")) return ccpvm_puts(out, "1024", 4);
    if (!strcmp(name, "CPC.SCR.Y")) return ccpvm_puts(out, "768", 3);
    if (!strcmp(name, "CPC.TIMER")) {
        sprintf(num, "%.3f", (double)clock() / CLOCKS_PER_SEC);
        return ccpvm_puts(out, num, -1);
    }
    return 0;
}

static void put(FILE *f, const char *p, int n)
{
    int i;
    for (i = 0; i < n; i++)
        if (p[i] == '\t') fputs("\\t", f);
        else if (p[i] == '\r') fputs("\\r", f);
        else if (p[i] == '\n') fputs("\\n", f);
        else fputc(p[i], f);
}

static void trace(void *user, char type, const char *a, int na, const char *b, int nb, const char *c, int nc)
{
    const host *h = user;
    FILE *f = h->trace ? h->trace : h->effects;
    fprintf(f, "%c\t", type);
    put(f, a, na); fputc('\t', f);
    put(f, b, nb); fputc('\t', f);
    put(f, c, nc); fputc('\n', f);
}

static void set_line(ccpvm *vm, const char *cmd, const char *name, int n, const char *val, int vn, const ccpvm_call *from)
{
    ccpvm_buf b = { 0, 0, 0 }, r = { 0, 0, 0 };
    ccpvm_puts(&b, cmd, -1);
    ccpvm_puts(&b, name, n);
    ccpvm_puts(&b, " = ", 3);
    if (ccpvm_puts(&b, val, vn)) ccpvm_exec_line(vm, b.p, b.n, from->key, from->level, &r);
    free(b.p);
    free(r.p);
}

static void syscall(void *user, ccpvm *vm, const ccpc_cmd *cmd, const char *line, int len, const ccpvm_call *from,
                    ccpvm_buf *ret)
{
    host *h = user;
    ccpc_str s;
    const char *hash = line[0] == '@' ? memchr(line, '#', (size_t)len) : NULL;
    const char *into = hash ? memchr(line, ' ', (size_t)len) : NULL;
    if (into && hash > into) into = NULL;
    if (into) set_line(vm, "SET/ ", hash + 1, (int)(into - hash - 1), "\\#NULL", 6, from);
    if (h->effects) {
        fprintf(h->effects, "S\t%d\t", from->level);
        put(h->effects, line, len);
        fputc('\n', h->effects);
    }
    if (!strcmp(cmd->id, "TXT")) {
        const char *text = memchr(line, '/', (size_t)len), *end = line + len;
        if (!text) return;
        text += text + 1 < end ? 2 : 1;
        if (line[0] == '@') {
            if (into) set_line(vm, "FIX/ ", hash + 1, (int)(into - hash - 1), text, (int)(end - text), from);
            return;
        }
        if (!h->quiet) { fwrite(text, 1, (size_t)(end - text), stdout); putchar('\n'); }
        return;
    }
    if (cmd->form == CCPC_F_GUIBLOCK || cmd->form == CCPC_F_CREATE || cmd->form == CCPC_F_PROP) {
        ccpc_str q;
        s.p = memchr(line, cmd->form == CCPC_F_PROP ? '.' : '/', (size_t)len);
        s.n = s.p ? len - (int)(s.p - line) : 0;
        ccpvm_puts(ret, "IUG:", 4);
        if (cmd->form == CCPC_F_CREATE) { ccpvm_puts(ret, "CREER!", 6); return; }
        ccpvm_puts(ret, cmd->id, -1);
        ccpvm_puts(ret, cmd->form == CCPC_F_PROP ? "=" : "_NOM=", -1);
        q = ccpc_trim(ccpc_sub(s, 1, s.n));
        ccpvm_puts(ret, q.p, q.n);
        if (ccpc_index(q, "/MODIF") >= 0) ccpvm_puts(ret, "~MODIF#", 7);
        return;
    }
    s.p = line;
    s.n = len;
    if (!strcmp(cmd->id, "CCP")) {
        for (; s.n > 6 && !same_n(s.p, "/TRACE", 6); s.p++, s.n--) ;
        if (s.n > 6 && h->trace) ccpvm_set_trace(vm, s.p[s.n - 1] != '0');
        return;
    }
    if (!strcmp(cmd->id, "SYS")) {
        for (; s.n >= 11 && !same_n(s.p, "/WITHOUTOS", 10); s.p++, s.n--) ;
        if (s.n >= 10 && same_n(s.p, "/WITHOUTOS", 10)) ccpvm_puts(ret, "SWITCH:OS_ID=#WITHOUT-SANSOS#", -1);
    }
}

/* Retours graphiques du noyau, sans dessin : seul l'enchainement compte */
static int objects;

static void *gui_open(void *user, const ccpvm_key *caller, const ccpvm_call *from)
{
    (void)user; (void)caller; (void)from;
    return calloc(1, sizeof(int));
}

static int gui(void *user, void *state, const char *line, int len, const ccpvm_call *from, const ccpvm_buf *ret)
{
    host *h = user;
    int *edit = state, own = 0;
    (void)from;
    if (h->effects) {
        fprintf(h->effects, "G\t%d\t", *edit);
        put(h->effects, line, len); fputc('\t', h->effects);
        put(h->effects, ret->p, ret->n); fputc('\n', h->effects);
    }
    if (ret->n >= 7 && !memcmp(ret->p + ret->n - 7, "~MODIF#", 7)) *edit = 1;
    if (ret->n == 10 && !memcmp(ret->p, "IUG:CREER!", 10)) { objects++; own = !*edit; *edit = 0; }
    return own;
}

static void gui_close(void *user, void *state) { (void)user; free(state); }

static int os_id(void *user, const char *name)
{
    /* Un numero stable par nom, distinct de l'OS 1 du demarrage */
    unsigned h = 2;
    (void)user;
    while (*name) h = h * 31 + (unsigned char)*name++;
    return (int)(h % 9000) + 2;
}

int ccpc_run(int argc, char **argv)
{
    static host h;
    ccpvm_host api;
    ccpvm_key key = { 1, 1, 1, 1, 0 };
    ccpvm_buf line = { 0, 0, 0 }, ret = { 0, 0, 0 };
    ccpvm_stats st;
    ccpvm *vm;
    const char *file = NULL, *path;
    unsigned flags = 0;
    int i, stats = 0, disasm = 0, ok = 1;
    clock_t t0;

    h.root = ".";
    for (i = 0; i < argc && ok; i++) {
        const char *a = argv[i], *v = i + 1 < argc ? argv[i + 1] : NULL;
        if (!strcmp(a, "--exact")) flags |= CCPVM_EXACT;
        else if (!strcmp(a, "--stats")) stats = 1;
        else if (!strcmp(a, "--disasm")) disasm = 1;
        else if (!strcmp(a, "-q")) h.quiet = 1;
        else if (a[0] != '-') { ok = !file; file = a; }
        else if (!v) ok = 0;
        else if (!strcmp(a, "--root")) { h.root = v; i++; }
        else if (!strcmp(a, "--out")) {      /* COMMAND.COM ne redirige pas stderr */
            if (!freopen(v, "w", stderr)) return 2;
            stats = h.quiet = 1;
            i++;
        } else if (!strcmp(a, "-D") && h.ndefs < 64) { h.defs[h.ndefs++] = v; i++; }
        else if (!strcmp(a, "--trace") || !strcmp(a, "--effects")) {
            FILE *f = strcmp(v, "-") ? fopen(v, "wb") : stdout;
            if (!f) { fprintf(stderr, "ccpc : ecriture impossible : %s\n", v); return 2; }
            if (a[2] == 't') h.trace = f; else h.effects = f;
            i++;
        } else if (!strcmp(a, "--map") && h.nmap < 16 && strchr(v, '=')) {
            char *eq = strchr(argv[++i], '=');
            *eq = 0;
            h.map[h.nmap].from = v;
            h.map[h.nmap++].to = eq + 1;
        } else ok = 0;
    }
    if (!ok || !file) {
        fputs("usage : ccpc run [options] FICHIER.CPC      (chemin vu par Cpcdos)\n"
              "  --root DIR          dossier CPCDOS\\ de ce PC (defaut : .)\n"
              "  --map PREFIXE=DIR   autre dossier pour les chemins commencant par PREFIXE\n"
              "  -D CPC.NOM=valeur   variable du noyau\n"
              "  --exact             interprete les lignes sans bytecode (reference)\n"
              "  --trace FICHIER     trace au format de CCP/ /TRACE\n"
              "  --effects FICHIER   variables ecrites et commandes noyau seulement\n"
              "  --out FICHIER       messages et mesures dans un fichier (DOS)\n"
              "  --stats, --disasm, -q\n", stderr);
        return 2;
    }
    memset(&api, 0, sizeof api);
    api.user = &h;
    api.read_file = read_file;
    api.file_stamp = file_stamp;
    api.kernel_var = kernel_var;
    api.syscall = syscall;
    api.os_id = os_id;
    api.gui_open = gui_open;
    api.gui = gui;
    api.gui_close = gui_close;
    api.trace = trace;
    vm = ccpvm_new(&api, flags);
    path = file;
    if (!vm) return 2;
    if (disasm) {
        ok = ccpvm_disasm(vm, path, stdout);
    } else {
        char *data = NULL;
        size_t len;
        ok = read_file(&h, path, &data, &len);
        free(data);
        if (ok) {
            ccpvm_set_trace(vm, h.trace ? 1 : h.effects ? 2 : 0);
            ccpvm_puts(&line, "EXE/ & ", 7);
            ccpvm_puts(&line, path, -1);
            t0 = clock();
            ok = ccpvm_exec_line(vm, line.p, line.n, &key, 2, &ret);
            if (stats) {
                ccpvm_get_stats(vm, &st);
                fprintf(stderr, "%.3f s, %lu lignes (%lu en exact dont %lu replis), %lu appels, %lu commandes, "
                        "%lu fichiers, %lu octets de code\n", (double)(clock() - t0) / CLOCKS_PER_SEC,
                        st.lines, st.exact, st.fallbacks, st.calls, st.syscalls, st.chunks, st.code_bytes);
            }
        }
    }
    if (!ok) fprintf(stderr, "ccpc : echec : %s\n", path);
    ccpvm_free(vm);
    free(line.p);
    free(ret.p);
    if (h.trace && h.trace != stdout) fclose(h.trace);
    if (h.effects && h.effects != stdout) fclose(h.effects);
    return ok ? 0 : 2;
}
