/* CCPVM : execution des scripts CpcdosC+ (phases 2 et 3).
 *
 * Deux moteurs partagent variables, fonctions et hote :
 *  - exact    : portage ligne a ligne de l'interpreteur FreeBASIC, qui sert de
 *               reference et de repli ;
 *  - bytecode : code compile depuis l'arbre de ccpc.h, qui repasse la main au
 *               moteur exact des qu'une valeur pourrait changer l'analyse. */
#ifndef CCPVM_H
#define CCPVM_H

#include "ccpc.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ccpvm ccpvm;

/* Identite d'une execution : la cle Cpcdos (kernel, OS, utilisateur, PID, TID) */
typedef struct { unsigned kernel, os, user, pid, tid; } ccpvm_key;

/* Chaine a longueur connue, toujours suivie d'un 0 */
typedef struct { char *p; int n, cap; } ccpvm_buf;
int ccpvm_puts(ccpvm_buf *b, const char *s, int n);     /* ajoute ; 0 si memoire */

/* D'ou vient une demande faite a l'hote */
typedef struct {
    const ccpvm_key *key;
    int level;
    unsigned flags;                         /* CCPC_PAUSE, CCPC_SAMEID (ccpc.h) */
    void *run;                              /* celui donne a ccpvm_exe */
} ccpvm_call;

/* Une fonction de l'hote peut rendre la main a un autre fil d'execution qui
 * utilise la meme VM, ou rappeler la VM elle-meme. */
typedef struct {
    void *user;
    /* Contenu d'un fichier (alloue par malloc) ; 0 s'il n'existe pas */
    int (*read_file)(void *user, const char *path, char **data, size_t *len);
    /* Date de modification, pour le cache ; NULL ou 0 : toujours relire */
    long (*file_stamp)(void *user, const char *path);
    /* Variable calculee CPC.* : 1 si connue */
    int (*kernel_var)(void *user, const char *name, const ccpvm_key *key, ccpvm_buf *out);
    /* Fonction noyau CPC.*(args) */
    int (*kernel_fn)(void *user, const char *name, const char *args, const ccpvm_call *from, ccpvm_buf *out);
    /* Commande non geree par la VM : ligne finale, deja substituee. C'est a
     * l'hote de vider d'abord la variable d'un "@#variable".
     * ret recoit le code de retour de l'interpreteur ("", "SWITCH:OS_ID=..."). */
    void (*syscall)(void *user, ccpvm *vm, const ccpc_cmd *cmd, const char *line, int len,
                    const ccpvm_call *from, ccpvm_buf *ret);
    /* Objets graphiques. Un fichier ou une fonction qui en declare a son etat :
     * gui_open le cree avant la premiere ligne (from->key : la cle du fichier),
     * gui recoit la ligne d'origine et le retour "IUG:..." de chaque commande, et
     * rend 1 si un objet a ete cree avec la cle du fichier : elle servira a ses
     * evenements, ses variables sont conservees. NULL : pas de graphisme. */
    void *(*gui_open)(void *user, const ccpvm_key *caller, const ccpvm_call *from);
    int (*gui)(void *user, void *gui, const char *line, int len, const ccpvm_call *from, const ccpvm_buf *ret);
    void (*gui_close)(void *user, void *gui);
    /* Commande inconnue ou variable introuvable : 1 si la ligne est un fichier
     * que l'hote a execute, 0 pour arreter le script (ERR_009) */
    int (*unknown)(void *user, const char *line, int len, const ccpvm_call *from);
    /* Numero de l'OS nomme, pour SYS/ /SWITCH ; -1 si inconnu */
    int (*os_id)(void *user, const char *name);
    void (*yield)(void *user);                          /* doevents(0) */
    int (*thread_id)(void *user);                       /* pour _EXE_TID_ ; NULL : 0 */
    /* Erreur a afficher : code du noyau ("ERR_015") et objet concerne */
    void (*message)(void *user, const char *code, const char *text, int len);
    /* Evenement au format de CCP/ /TRACE (LANGAGE.md 12) */
    void (*trace)(void *user, char type, const char *a, int na, const char *b, int nb,
                  const char *c, int nc);
} ccpvm_host;

#define CCPVM_EXACT 1           /* n'utilise pas le bytecode */
/* Dans le noyau : DECLARE/ passe par l'hote, qui appelle ccpvm_declare en retour */
#define CCPVM_KERNEL 2

ccpvm *ccpvm_new(const ccpvm_host *host, unsigned flags);
void ccpvm_free(ccpvm *vm);
/* 0 : rien ; 1 : trace complete, comme le noyau ; 2 : seulement les variables */
void ccpvm_set_trace(ccpvm *vm, int mode);
/* 1 : les EXE/ des fichiers passent par host->syscall au lieu de rester dans la VM */
void ccpvm_set_delegate(ccpvm *vm, int on);
int ccpvm_tracing(const ccpvm *vm);
void ccpvm_stop(ccpvm *vm);     /* arrete tout au prochain point de controle */

/* Execute une ligne comme le ferait la console. ret : code de retour */
int ccpvm_exec_line(ccpvm *vm, const char *line, int len, const ccpvm_key *key, int level,
                    ccpvm_buf *ret);
/* Execute les parametres d'un EXE/ deja substitue. same_id : garde la cle.
 * run est rendu tel quel a l'hote. 0 si l'hote doit s'en charger (programme, thread). */
int ccpvm_exe(ccpvm *vm, const char *param, int len, const ccpvm_key *key, int level, int same_id,
              void *run, ccpvm_buf *ret);
/* Entree index (1..) de la table des fonctions declarees */
int ccpvm_declare(ccpvm *vm, int index, const char *name, int argc, int level, const char *src);
/* TID libre pour une execution menee par l'hote sous l'identite from. end :
 * efface ses variables, sauf si un objet cree s'en sert encore (keep). */
unsigned ccpvm_tid_new(ccpvm *vm, const ccpvm_key *from);
void ccpvm_tid_end(ccpvm *vm, unsigned tid, int keep);

/* Acces aux variables depuis l'hote */
int ccpvm_get(ccpvm *vm, const char *name, int len, int level, const ccpvm_key *key, ccpvm_buf *out);
int ccpvm_set(ccpvm *vm, const char *name, int len, const char *val, int vlen, int level,
              const ccpvm_key *key);                    /* niveau effectif, 0 si memoire */
int ccpvm_delete(ccpvm *vm, const char *name, int len, int level, const ccpvm_key *key); /* 1 si trouvee */
int ccpvm_level(ccpvm *vm, const char *name, int len, const ccpvm_key *key);    /* 0 si absente */
/* Variable numero n (0, 1...) d'un niveau, tous proprietaires confondus :
 * taille de son contenu, ou -1 apres la derniere */
int ccpvm_nth(ccpvm *vm, int level, int n, const char **name);

/* Calcul /C( ) : text est la ligne entiere, reecrite sur place */
int ccpvm_calc(ccpvm_buf *text);
double ccpvm_val(const char *s, int n);                 /* VAL de FreeBASIC */
int ccpvm_str(double v, char out[32]);                  /* STR de FreeBASIC */

typedef struct {
    unsigned long lines;        /* lignes executees */
    unsigned long exact;        /* lignes passees par le moteur exact */
    unsigned long fallbacks;    /* ... dont valeur a risque ou variable absente */
    unsigned long syscalls, calls, chunks, code_bytes;
} ccpvm_stats;
void ccpvm_get_stats(const ccpvm *vm, ccpvm_stats *out);

/* Compile un fichier et liste son bytecode ; 0 s'il est illisible */
int ccpvm_disasm(ccpvm *vm, const char *path, FILE *f);

#ifdef __cplusplus
}
#endif
#endif
