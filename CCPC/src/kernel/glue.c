/* Pont entre le noyau FreeBASIC et la VM (phase 3).
 *
 * ccpc_k_* : appele par le noyau, declare dans OS2.1/Cpcdos/Include/CCPC.bi.
 * ccpc_h_* : fourni par le noyau, dans OS2.1/Cpcdos/CpcdosCP/CCPC.bas.
 *
 * Les cles Cpcdos y sont des "double" de 36 bits. Aucun verrou : les threads
 * (GNU Pth) ne changent que pendant un appel a ccpc_h_*. */
#include "ccpvm.h"
#include "../compiler/internal.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <dir.h>
#include <dos.h>
#include <go32.h>
#include <sys/farptr.h>

void ccpc_h_syscall(const char *line, double key, int level, int p1, const char *p2, void *out);
int ccpc_h_var(const char *name, double key, void *out);
void ccpc_h_fn(const char *name, const char *args, double key, int level, int p1, const char *p2, void *out);
int ccpc_h_unknown(const char *line, double key);
int ccpc_h_os(const char *name);
int ccpc_h_thread(void);
void ccpc_h_yield(void);
void ccpc_h_busy(int on);
void *ccpc_h_gui_open(double caller, double key);
int ccpc_h_gui(void *gui, const char *ret, const char *line, double key, int level, int p1, const char *p2);
void ccpc_h_gui_close(void *gui);
void ccpc_h_path(const char *path, void *out);
void ccpc_h_message(const char *code, const char *text);
void ccpc_h_trace(const char *type, const char *a, const char *b, const char *c);

/* Contexte d'un EXE/ : redirection de la sortie (Param_1, Param_2 du noyau) */
typedef struct { int p1, busy, discreet; const char *p2; } run;

static ccpvm *vm;

/* Avance a chaque retour au noyau, seul moment ou un fichier peut changer */
static unsigned kernel_calls = 1;

static ccpvm_key split(double d)
{
    unsigned long long n = (unsigned long long)d;
    ccpvm_key k;
    k.tid = (unsigned)(n & 4095);
    k.pid = (unsigned)(n >> 12 & 255);
    k.user = (unsigned)(n >> 20 & 255);
    k.os = (unsigned)(n >> 28 & 15);
    k.kernel = (unsigned)(n >> 32 & 15);
    return k;
}

static double join(const ccpvm_key *k)
{
    return (double)((unsigned long long)(k->kernel & 15) << 32 | (unsigned long long)(k->os & 15) << 28 |
                    (k->user & 255) << 20 | (k->pid & 255) << 12 | (k->tid & 4095));
}

/* Le noyau rend ses chaines par ici : out est un ccpvm_buf */
void ccpc_k_put(void *out, const char *s, int n) { if (s && n > 0) ccpvm_puts(out, s, n); }

/* --- Hote de la VM ----------------------------------------------------------- */

static int read_file(void *user, const char *path, char **data, size_t *len)
{
    ccpvm_buf full = { 0, 0, 0 };
    FILE *f = NULL;
    long n;
    (void)user;
    ccpc_h_path(path, &full);
    if (full.p) f = fopen(full.p, "rb");
    free(full.p);
    if (!f) return 0;
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    rewind(f);
    *data = n >= 0 ? malloc((size_t)n + 1) : NULL;
    if (*data) *len = fread(*data, 1, (size_t)n, f);
    fclose(f);
    return *data != NULL;
}

/* Date et taille en un seul appel au DOS (stat() en fait beaucoup plus) */
static long dos_stamp(const char *path)
{
    ccpvm_buf full = { 0, 0, 0 };
    struct ffblk f;
    struct tm t;
    int ok;
    ccpc_h_path(path, &full);
    ok = full.p && !findfirst(full.p, &f, FA_RDONLY | FA_HIDDEN | FA_SYSTEM | FA_ARCH);
    free(full.p);
    if (!ok) return 0;
    memset(&t, 0, sizeof t);
    t.tm_year = (f.ff_fdate >> 9 & 127) + 80;
    t.tm_mon = (f.ff_fdate >> 5 & 15) - 1;
    t.tm_mday = f.ff_fdate & 31;
    t.tm_hour = f.ff_ftime >> 11 & 31;
    t.tm_min = f.ff_ftime >> 5 & 63;
    t.tm_sec = (f.ff_ftime & 31) * 2;
    t.tm_isdst = -1;
    /* La date avance par pas de 2 s : un fichier tout juste ecrit peut changer
     * encore sans que cela se voie, on le relit */
    if (labs((long)(time(NULL) - mktime(&t))) < 4) return 0;
    return (long)((((unsigned long)f.ff_fdate << 16 | f.ff_ftime) ^ (unsigned long)f.ff_fsize << 7) & 0x7FFFFFFF) | 1;
}

static long file_stamp(void *user, const char *path)
{
    static struct { unsigned when; long stamp; char path[88]; } seen[32];
    unsigned h = 5381;
    size_t n;
    (void)user;
    for (n = 0; path[n]; n++) h = h * 33 + (unsigned char)path[n];
    h %= 32;
    if (n >= sizeof seen[h].path) return dos_stamp(path);
    if (seen[h].when != kernel_calls || strcmp(seen[h].path, path)) {
        seen[h].stamp = dos_stamp(path);
        seen[h].when = kernel_calls;
        memcpy(seen[h].path, path, n + 1);
    }
    return seen[h].stamp;
}

static int kernel_var(void *user, const char *name, const ccpvm_key *key, ccpvm_buf *out)
{
    (void)user;
    return ccpc_h_var(name, join(key), out);
}

static int kernel_fn(void *user, const char *name, const char *args, const ccpvm_call *from, ccpvm_buf *out)
{
    const run *r = from->run;
    (void)user;
    kernel_calls++;
    ccpc_h_fn(name, args ? args : "", join(from->key), from->level, r->p1, r->p2, out);
    return 1;
}

static void syscall(void *user, ccpvm *m, const ccpc_cmd *cmd, const char *line, int len, const ccpvm_call *from, ccpvm_buf *ret)
{
    run *r = from->run;
    ccpvm_buf b = { 0, 0, 0 };
    (void)user; (void)m; (void)cmd;
    /* CpcdosCP_SHELL reconnait ces deux options en fin de ligne prete */
    if (from->flags & (CCPC_PAUSE | CCPC_SAMEID)) {
        ccpvm_puts(&b, line, len);
        if (from->flags & CCPC_SAMEID) ccpvm_puts(&b, "\\#SAMEID", 8);
        if (from->flags & CCPC_PAUSE) ccpvm_puts(&b, "\\#PAUSE", 7);
        if (b.p) line = b.p;
    }
    /* Sablier : inutile pour un fichier qui n'appelle pas le noyau */
    if (!r->busy && !r->discreet) { ccpc_h_busy(1); r->busy = 1; }
    kernel_calls++;
    ccpc_h_syscall(line, join(from->key), from->level, r->p1, r->p2, ret);
    free(b.p);
    if (ret->n == 13 && !memcmp(ret->p, "#DISCRETION:", 12)) {
        r->discreet = ret->p[12] == '1';
        if (r->discreet == r->busy) { ccpc_h_busy(!r->busy); r->busy = !r->busy; }
    }
}

static void *gui_open(void *user, const ccpvm_key *caller, const ccpvm_call *from)
{
    (void)user;
    return ccpc_h_gui_open(join(caller), join(from->key));
}

static int gui(void *user, void *state, const char *line, int len, const ccpvm_call *from, const ccpvm_buf *ret)
{
    const run *r = from->run;
    ccpvm_buf b = { 0, 0, 0 };
    int own = 0;
    (void)user;
    kernel_calls++;
    if (state && ccpvm_puts(&b, line, len)) own = ccpc_h_gui(state, ret->p, b.p, join(from->key), from->level, r->p1, r->p2);
    free(b.p);
    return own;
}

static void gui_close(void *user, void *state) { (void)user; ccpc_h_gui_close(state); }

static int unknown(void *user, const char *line, int len, const ccpvm_call *from)
{
    ccpvm_buf b = { 0, 0, 0 };
    int ok;
    (void)user;
    kernel_calls++;
    ok = ccpvm_puts(&b, line, len) && ccpc_h_unknown(b.p, join(from->key));
    free(b.p);
    return ok;
}

static int os_id(void *user, const char *name) { (void)user; return ccpc_h_os(name); }

/* La VM appelle ceci toutes les 25 lignes, comme l'ancien interpreteur. Mais
 * ceder la main peut attendre le prochain battement d'horloge (55 ms) : le faire
 * une fois par battement suffit aux autres threads. */
static void yield(void *user)
{
    static unsigned long last;
    static int skipped;
    unsigned long now = _farpeekl(_dos_ds, 0x46C);
    (void)user;
    if (now == last && ++skipped < 4000) return;
    ccpc_h_yield();
    kernel_calls++;
    last = _farpeekl(_dos_ds, 0x46C);
    skipped = 0;
}

/* Battements d'horloge du BIOS */
int ccpc_k_tick(void) { return (int)_farpeekl(_dos_ds, 0x46C); }

static int thread_id(void *user) { (void)user; return ccpc_h_thread(); }

static void message(void *user, const char *code, const char *text, int len)
{
    ccpvm_buf b = { 0, 0, 0 };
    (void)user;
    if (ccpvm_puts(&b, text, len)) ccpc_h_message(code, b.p);
    free(b.p);
}

static void trace(void *user, char type, const char *a, int na, const char *b, int nb, const char *c, int nc)
{
    ccpvm_buf x = { 0, 0, 0 }, y = { 0, 0, 0 }, z = { 0, 0, 0 };
    char t[2] = { 0, 0 };
    (void)user;
    t[0] = type;
    if (ccpvm_puts(&x, a, na) && ccpvm_puts(&y, b, nb) && ccpvm_puts(&z, c, nc)) ccpc_h_trace(t, x.p, y.p, z.p);
    free(x.p);
    free(y.p);
    free(z.p);
}

/* --- Appels du noyau ----------------------------------------------------------- */

int ccpc_k_init(void)
{
    ccpvm_host h;
    if (vm) return 1;
    memset(&h, 0, sizeof h);
    h.read_file = read_file;
    h.file_stamp = file_stamp;
    h.kernel_var = kernel_var;
    h.kernel_fn = kernel_fn;
    h.syscall = syscall;
    h.gui_open = gui_open;
    h.gui = gui;
    h.gui_close = gui_close;
    h.unknown = unknown;
    h.os_id = os_id;
    h.yield = yield;
    h.thread_id = thread_id;
    h.message = message;
    h.trace = trace;
    vm = ccpvm_new(&h, CCPVM_KERNEL);
    return vm != NULL;
}

/* CCP/ /ENGINE : a 0, les EXE/ des fichiers en cours dans la VM reviennent au noyau */
void ccpc_k_engine(int on) { if (ccpc_k_init()) ccpvm_set_delegate(vm, !on); }

void ccpc_k_trace(int mode) { if (ccpc_k_init()) ccpvm_set_trace(vm, mode); }

static int find(const char *s, const char *w)
{
    ccpc_str t;
    t.p = s;
    t.n = (int)strlen(s);
    return ccpc_index(t, w);
}

/* Execute "EXE/ param". NULL : a faire par le noyau. La chaine
 * rendue vaut jusqu'au prochain appel. */
const char *ccpc_k_exe(const char *param, double key, int level, int same_key, int p1, const char *p2)
{
    static ccpvm_buf last;
    ccpvm_buf ret = { 0, 0, 0 };
    ccpvm_key k = split(key);
    run r;
    int ok, fn, at, end;
    if (!param || !ccpc_k_init()) return NULL;
    /* Fonction du noyau : la table est a lui (Fonction_Noyau, CMD_EXE.bas) */
    fn = find(param, "/FN:");
    if (fn >= 0) {
        at = find(param + fn, "CPC.");
        end = find(param + fn, "(");
        if (at >= 0 && (end < 0 || at < end)) return NULL;
    }
    kernel_calls++;
    r.p1 = p1;
    r.p2 = p2 ? p2 : "";
    r.busy = r.discreet = 0;
    ok = ccpvm_exe(vm, param, (int)strlen(param), &k, level, same_key, &r, &ret);
    if (r.busy) ccpc_h_busy(0);
    if (!ok) { free(ret.p); return NULL; }
    free(last.p);
    last = ret;
    return last.p ? last.p : "";
}

int ccpc_k_set(const char *name, const char *val, int len, int level, double key)
{
    ccpvm_key k = split(key);
    return ccpc_k_init() ? ccpvm_set(vm, name ? name : "", -1, val ? val : "", val ? len : 0, level, &k) : 0;
}

/* Longueur, ou -1 si la variable est absente ; *out vaut jusqu'au prochain appel */
int ccpc_k_get(const char *name, int level, double key, const char **out)
{
    static ccpvm_buf last;
    ccpvm_key k = split(key);
    if (!name || !ccpc_k_init() || !ccpvm_get(vm, name, -1, level, &k, &last)) return -1;
    *out = last.p;
    return last.n;
}

int ccpc_k_delete(const char *name, int level, double key)
{
    ccpvm_key k = split(key);
    return name && ccpc_k_init() ? ccpvm_delete(vm, name, -1, level, &k) : 0;
}

int ccpc_k_level(const char *name, double key)
{
    ccpvm_key k = split(key);
    return name && ccpc_k_init() ? ccpvm_level(vm, name, -1, &k) : 0;
}

int ccpc_k_nth(int level, int n, const char **name) { return vm ? ccpvm_nth(vm, level, n, name) : -1; }

void ccpc_k_declare(int index, const char *name, int argc, int level, const char *src)
{
    if (name && ccpc_k_init()) ccpvm_declare(vm, index, name, argc, level, src ? src : "");
}

int ccpc_k_tid_new(double key)
{
    ccpvm_key k = split(key);
    return ccpc_k_init() ? (int)ccpvm_tid_new(vm, &k) : 0;
}

void ccpc_k_tid_end(int tid, int keep) { if (vm) ccpvm_tid_end(vm, (unsigned)tid, keep); }

void ccpc_k_stats(ccpvm_stats *out)
{
    memset(out, 0, sizeof *out);
    if (vm) ccpvm_get_stats(vm, out);
}
