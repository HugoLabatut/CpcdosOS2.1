#ifndef CCPVM_INTERNAL_H
#define CCPVM_INTERNAL_H

#include "ccpvm.h"
#include "../compiler/internal.h"

/* --- Chaines ------------------------------------------------------------- */
int ccpvm_reserve(ccpvm_buf *b, int n);
int ccpvm_assign(ccpvm_buf *b, const char *s, int n);
int ccpvm_splice(ccpvm_buf *b, int at, int del, const char *s, int n);

/* Entier positif de 1 a 9 chiffres : 1 si s en est un, valeur dans *out.
 * Presque tous les nombres des scripts en sont. Une version i386 en assembleur a
 * ete ecrite et mesuree : 8 % d'instructions en moins, pas assez (ARCHITECTURE 7) */
static inline int prim_int(const char *s, int n, int *out)
{
    unsigned v = 0, d;
    if (n < 1 || n > 9) return 0;
    do {
        d = (unsigned)(unsigned char)*s++ - '0';
        if (d > 9) return 0;
        v = v * 10 + d;
    } while (--n);
    *out = (int)v;
    return 1;
}

/* Valeur immuable a comptage de references. Les traits disent si la valeur,
 * une fois inseree dans une ligne, peut en changer l'analyse. */
typedef struct {
    int ref, n;
    unsigned char scanned, traits;
    char p[1];
} rstr;
#define T_PCT    0x01       /* contient % */
#define T_CALC   0x02       /* contient /C( */
#define T_META   0x04       /* contient /F: , \# ou ##, ou peut en former un */
#define T_COND   0x08       /* contient ", : ou un operateur de comparaison */
#define T_NAME   0x10       /* pas utilisable telle quelle dans un nom de variable */
#define T_SLASH  0x20       /* finit par \ : \% serait litteral */
#define T_EMPTY  0x40
#define T_CSTART 0x80       /* apres un '/', formerait /C( */

rstr *rs_alloc(int n);                      /* contenu a remplir */
rstr *rs_new(const char *p, int n);
void rs_drop(rstr *s);
static inline void rs_free(rstr *s) { if (s && !--s->ref) rs_drop(s); }
#define rs_ref(s) ((s)->ref++, (s))
unsigned rs_traits(rstr *s);

/* --- Variables ----------------------------------------------------------- */
typedef struct scope {
    int ref, keep;                          /* keep : ne rien effacer a la fin */
    ccpvm_key key;
    const ccpc_str *path;                   /* _EXE_* pas encore poses (appel /F:) */
    struct var *vars;                       /* niveaux 1 et 2 crees ici */
    struct scope **slot;                    /* case de vm->tids, ou NULL */
    int depth;                              /* imbrication des executions */
} scope;

typedef struct var {
    struct var *next;                       /* meme nom */
    struct var *snext, **sprev;             /* meme scope */
    struct sym *sym;
    int level;
    ccpvm_key key;
    rstr *val;
} var;

typedef struct sym { struct sym *hnext; var *vars; unsigned hash; int n; char p[1]; } sym;

typedef struct { sym **tab; unsigned size, count; } vars;

int ccpvm_calc_full(ccpvm_buf *text);       /* ccpvm_calc sans raccourci, pour les tests */
rstr *calc_quick(const rstr *v);            /* /C(a op b) simple, sinon NULL */
int vars_init(vars *v);
int vars_step(sym *s, const ccpvm_key *k, int by);       /* ++ ou -- sur place, 0 si impossible */
void vars_free(vars *v);
sym *vars_sym(vars *v, const char *p, int n);           /* met en majuscules */
/* Valeur lue au niveau demande, NULL si introuvable. Ne prend pas de reference */
rstr *vars_get(sym *s, int level, const ccpvm_key *k);
/* Prend possession de val ; renvoie le niveau effectif, 0 si memoire */
int vars_set(sym *s, rstr *val, int level, scope *sc);
void vars_delete(sym *s, int level, const ccpvm_key *k, int *found);
int vars_level(sym *s, const ccpvm_key *k);              /* 0 si introuvable */
scope *scope_new(const ccpvm_key *k);
void scope_release(scope *s);

/* --- Bytecode ------------------------------------------------------------- */
/* Operandes : b = octet, k = constante (u16), s = symbole (u16), c = appel
 * (u16), n = commande (u16), a = adresse (u32), l = ligne (u32).
 * Quand une valeur porte un trait interdit, toute la ligne repart dans le
 * moteur exact : aucune instruction a effet ne precede donc un VAR/NEED de la
 * meme ligne, sauf CALL dont le resultat est transmis. */
#define CCPVM_OPS(X) \
    X(END,    "")       /* fin de fichier */ \
    X(LINE,   "l")      /* debut de ligne */ \
    X(EVAL,   "")       /* execute la ligne source par le moteur exact */ \
    X(EVALV,  "")       /* depile le resultat d'un /F: seul sur sa ligne et l'execute */ \
    X(CONST,  "k")      /* empile une constante */ \
    X(VAR,    "sb")     /* empile une variable ; traits interdits */ \
    X(VARX,   "kb")     /* idem, nom avec [indice], CPC.* ou _EXE_* */ \
    X(NEED,   "sb")     /* verifie une variable sans l'empiler */ \
    X(NEEDX,  "kb") \
    X(CHECK,  "b")      /* refuse les traits du sommet */ \
    X(CONCAT, "b")      /* remplace n valeurs par leur concatenation */ \
    X(CALC,   "")       /* calcule /C( dans le sommet */ \
    X(CALL,   "c")      /* appel /F: ; empile le retour */ \
    X(LOAD,   "b")      /* empile la valeur n de la pile */ \
    X(DROP,   "") \
    X(SET,    "s")      /* depile dans une variable */ \
    X(SETD,   "")       /* depile valeur puis nom */ \
    X(INC,    "s") \
    X(DEC,    "s") \
    X(JMP,    "a") \
    X(JNOT,   "ba")     /* depile b puis a ; saute si (a op b) est faux */ \
    X(IFB,    "ba")     /* IF/ multiligne : empile son etat, saute si faux */ \
    X(ELSE,   "a") \
    X(ENDIF,  "") \
    X(FUNC,   "a")      /* FUNCTION/ rencontre en sequence : saute le corps */ \
    X(LEVEL,  "b")      /* CCP/ /SET.LEVEL = n */ \
    X(SYS,    "nb")     /* depile la ligne finale ; 1 = retour ignore */ \
    X(RET,    "")       /* RETURN/ : depile la valeur */ \
    X(STOP,   "")

enum {
#define X(name, args) OP_##name,
    CCPVM_OPS(X)
#undef X
    OP_COUNT
};

typedef struct {                            /* FUNCTION/ nom(params) */
    ccpc_str line;                          /* ligne entiere */
    int nparams, body, end;                 /* corps : lignes body a end - 1 */
    int gui;                                /* declare des objets graphiques */
    ccpc_str params[24];
} fn_def;

typedef struct call_site {                  /* /F:nom(args) */
    ccpc_str name, raw;                     /* raw : texte entre parentheses */
    int nargs, percent;                     /* percent : raw a deux % ou plus */
    struct { ccpc_str text; sym *s; rstr *k; } args[24];
    /* resolution memorisee, valable tant que vm->epoch n'a pas change */
    unsigned long epoch;
    ccpc_str src;
    struct chunk *chunk;
    int fn;
} call_site;

typedef struct chunk {
    int ref;
    char *path;                             /* en majuscules */
    char *data, *upper;                     /* upper : copie en majuscules, ou NULL */
    size_t len;
    long stamp;
    int gui;                                /* idem, hors des fonctions */
    ccpc_unit *u;
    unsigned char *code;
    unsigned ncode, capcode;
    unsigned *line_pc;                      /* indice de ligne -> adresse */
    rstr **k;
    int nk;
    sym **syms;
    int nsyms;
    call_site *calls;
    int ncalls;
    fn_def *fns;
    int nfns;
    struct chunk *next;
} chunk;

/* emit.c */
int chunk_compile(ccpvm *vm, chunk *c);     /* 0 si memoire */
void chunk_disasm(const chunk *c, FILE *f);

/* --- Machine --------------------------------------------------------------- */
typedef struct frame {
    void *run;                              /* de ccpvm_exe */
    chunk *c;
    scope *sc;
    int level;                              /* niveau du fichier */
    int cur;                                /* niveau de la ligne en cours */
    int first;                              /* premiere ligne d'une fonction : niveau 1 */
    int err50;                              /* une ligne a rendu ERR_050 */
    const ccpvm_key *caller;
    void *gui;                              /* objet graphique en cours, a l'hote */
} frame;

typedef struct { char *name, *src; int argc, level; } declared;

#define FIRST_TID 1000          /* au-dessous : threads du noyau */
#define MAX_TID 4096            /* une cle en code 12 bits */
#define KEPT ((scope *)1)       /* TID encore employe par un objet graphique */

struct ccpvm {
    ccpvm_host host;
    unsigned flags;
    int trace, delegate, stop, oom, since_yield;
    vars v;
    chunk *chunks;
    declared *decl;
    int ndecl;
    unsigned long epoch;                    /* change si un fichier ou une fonction a pu changer */
    unsigned next_tid;
    scope *tids[MAX_TID];                   /* executions en cours */
    ccpvm_stats st;
};

/* Retour d'une ligne ou d'un fichier */
typedef enum { R_NONE, R_GOTO, R_IF_THEN, R_IF_ELSE, R_IF_END, R_STOP, R_ERROR, R_RETURN,
               R_TAIL, R_BACK, R_FUNC, R_FUNC_END, R_LEVEL, R_OTHER, R_REFUSED } rcode;

#define MAX_DEPTH 200
#define MAX_LINE (1 << 24)      /* au-dela, le script s'emballe : arret */

/* Pile des IF/ multilignes : 1 alors, 2 sinon, 3 alors deja fait */
typedef struct { unsigned char *p; int n, cap; } pile;
int pile_push(pile *s, int state);

/* exact.c */
/* called : valeur deja obtenue du /F: de la ligne, NULL s'il reste a appeler */
rcode exact_line(ccpvm *vm, frame *f, ccpc_str line, const rstr *called, ccpvm_buf *ret);
/* Execute les lignes a partir de l'indice from */
rcode exact_run(ccpvm *vm, frame *f, int from, int in_fn, pile *ifs, ccpvm_buf *ret);
rcode classify(const ccpvm_buf *ret);
void after_line(ccpvm *vm, frame *f, ccpc_str line, rcode r, const ccpvm_buf *ret);
int skip_block(const ccpc_unit *u, int from, int state);    /* indice de la ligne suivante */
int skip_function(const ccpc_unit *u, int from);
int line_is_else(ccpc_str s);
int line_is_comment(ccpc_str s);
int level_option(ccpc_str p);                               /* CCP/ /SET.LEVEL = n, ou 0 */
int ccpvm_compare(ccpc_op op, ccpc_str a, ccpc_str b);
void set_value(ccpvm *vm, frame *f, sym *y, rstr *v, int level);    /* prend v */
void step_var(ccpvm *vm, frame *f, sym *y, int by);         /* ++ et -- */
int call_function(ccpvm *vm, frame *f, ccpc_str name, ccpc_str raw, call_site *site, ccpvm_buf *out);
void do_syscall(ccpvm *vm, frame *f, const ccpc_cmd *cmd, const char *line, int n, unsigned flags, ccpvm_buf *ret);
/* p : ce qui suit EXE/ */
rcode do_exe(ccpvm *vm, frame *f, const ccpc_cmd *cmd, ccpc_str line, ccpc_str p, int same_id, ccpvm_buf *ret);
int declare(ccpvm *vm, int i, ccpc_str name, int argc, int level, const char *src);    /* i = 0.. */
void trace_line(ccpvm *vm, frame *f, int lineno, ccpc_str text);
void trace_ret(ccpvm *vm, const ccpvm_buf *ret);
rstr *read_var(ccpvm *vm, const char *name, int n, int level, const ccpvm_key *k); /* + ref */
void need_exe_vars(ccpvm *vm, scope *sc);
rstr *read_plain(ccpvm *vm, const char *name, int n, int level, const ccpvm_key *k);    /* sans CPC.* */
void message(ccpvm *vm, const char *code, ccpc_str text);
void yield_now(ccpvm *vm);
static inline void tick(ccpvm *vm)
{
    vm->st.lines++;
    if (++vm->since_yield > 24) yield_now(vm);
}

/* vm.c */
rcode run_chunk(ccpvm *vm, frame *f, int from, ccpvm_buf *ret);
chunk *chunk_get(ccpvm *vm, const char *path, int n);       /* + ref */
void chunk_release(chunk *c);
const ccpc_cmd *find_command(unsigned index);
scope *scope_of(ccpvm *vm, const ccpvm_key *k);             /* execution en cours, ou NULL */
unsigned tid_new(ccpvm *vm);
#endif
