/* CCPC : front-end du compilateur CpcdosC+ (phase 1).
 *
 * Le comportement suit LANGAGE.md, mode "compat". Toutes les chaines sont des
 * octets (CP437/CP850), jamais supposes UTF-8, et ne sont pas terminees par 0. */
#ifndef CCPC_H
#define CCPC_H

#include <stddef.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct { const char *p; int n; } ccpc_str;

/* --- Mots-cles ---------------------------------------------------------- */
typedef enum {
    CCPC_F_REST, CCPC_F_ASSIGN, CCPC_F_LABEL, CCPC_F_OPTS, CCPC_F_EXE,
    CCPC_F_GUIBLOCK, CCPC_F_COND, CCPC_F_END, CCPC_F_FUNC, CCPC_F_DECLARE,
    CCPC_F_STOP, CCPC_F_RETURN, CCPC_F_CREATE, CCPC_F_COMMENT, CCPC_F_PROP
} ccpc_form;

typedef struct {
    int index;              /* index dans la table du noyau */
    const char *id, *fr, *en;
    ccpc_form form;
} ccpc_cmd;

/* Premiere entree contenue dans le mot (deja borne par l'appelant), sans
 * tenir compte de la casse ; NULL si aucune. *len recoit la longueur du
 * mot-cle reconnu (FR ou EN). LANGAGE.md 3.1 */
const ccpc_cmd *ccpc_find_cmd(ccpc_str word, int *len);

/* --- Gabarits : texte avec substitutions -------------------------------- */
typedef enum { CCPC_P_LIT, CCPC_P_VAR, CCPC_P_CALC, CCPC_P_CALL } ccpc_part_kind;

typedef struct ccpc_tpl ccpc_tpl;
typedef struct ccpc_part {
    ccpc_part_kind kind;
    ccpc_str text;              /* LIT : texte ; VAR, CALL : nom ; CALC : expression */
    ccpc_tpl *args;             /* CALL : nargs gabarits ; CALC : 1 gabarit */
    int nargs;
    struct ccpc_part *next;
} ccpc_part;

struct ccpc_tpl { ccpc_str src; ccpc_part *parts; };

/* --- Arbre --------------------------------------------------------------- */
typedef enum {
    CCPC_N_CMD,         /* commande noyau : cmd, a = parametre */
    CCPC_N_SET,         /* name, a = valeur */
    CCPC_N_SETRANGE,    /* name = "T[1 TO 5]", a = valeur */
    CCPC_N_INC,         /* name++ */
    CCPC_N_DEC,         /* name-- */
    CCPC_N_SETOPT,      /* SET/ /S, /Q, /KEY, /WKEY... : a = parametre */
    CCPC_N_GOTO,        /* name, ou a si le label est dynamique */
    CCPC_N_LABEL,       /* name */
    CCPC_N_IF,          /* a op b, body = alors, orelse = sinon */
    CCPC_N_FUNC,        /* name, params, body */
    CCPC_N_DECLARE,     /* name, params, level */
    CCPC_N_RETURN,      /* a */
    CCPC_N_STOP,
    CCPC_N_EXE,         /* a = chemin, mode */
    CCPC_N_GUIBLOCK,    /* cmd, a = nom, body */
    CCPC_N_PROP,        /* cmd, a = texte apres la propriete, capture */
    CCPC_N_CREATE,      /* capture */
    CCPC_N_CALL,        /* ligne commencant par /F: ; le retour est reexecute */
    CCPC_N_EVAL,        /* ligne dynamique : a = texte a reanalyser */
    CCPC_N_UNKNOWN,     /* aucune commande reconnue */
    CCPC_N_KINDS
} ccpc_kind;

/* Dans l'ordre de priorite de l'interpreteur (LANGAGE.md 5) */
typedef enum {
    CCPC_OP_NCONTAINS, CCPC_OP_NLE, CCPC_OP_NGE, CCPC_OP_NGT, CCPC_OP_NLT,
    CCPC_OP_CONTAINS, CCPC_OP_GT, CCPC_OP_LT, CCPC_OP_LE, CCPC_OP_GE,
    CCPC_OP_EQ, CCPC_OP_NE
} ccpc_op;

enum { CCPC_EXE_TAIL, CCPC_EXE_RETURN, CCPC_EXE_THREAD };

/* Drapeaux de noeud */
#define CCPC_NO_VAR   0x01      /* \#NO-VAR : pas de substitution */
#define CCPC_NO_FN    0x02      /* \#NO-FN : pas d'appel /F: */
#define CCPC_PAUSE    0x04      /* \#PAUSE */
#define CCPC_SAMEID   0x08      /* \#SAMEID */
#define CCPC_HOIST    0x10      /* IF/ : un /F: de la ligne s'execute AVANT le test */
#define CCPC_GUARD    0x20      /* IF/ : une valeur peut contenir operateur ou guillemet */
#define CCPC_CAPFILE  0x40      /* capture @$fichier et non @#variable */
#define CCPC_SILENT   0x80      /* @ : sans affichage */

typedef struct ccpc_node {
    ccpc_kind kind;
    int line;
    unsigned flags;
    const ccpc_cmd *cmd;
    ccpc_str src;               /* texte de l'instruction, sans les blancs de tete */
    ccpc_str name, capture;
    ccpc_tpl a, b;
    ccpc_op op;
    int mode, level;
    int orelse_inline;          /* IF/ multiligne avec un else: sur sa ligne */
    ccpc_str *params;
    int nparams;
    struct ccpc_node *body, *orelse, *next;
} ccpc_node;

typedef struct ccpc_diag {
    int line, error;            /* error = 0 : avertissement */
    char msg[160];
    struct ccpc_diag *next;
} ccpc_diag;

/* Ligne logique telle que lue par EXE/ (avant suppression des commentaires) */
typedef struct { ccpc_str text; int ignored; } ccpc_line;

typedef struct {
    const char *file;
    ccpc_line *lines;           /* lines[0] = ligne 1 */
    int nlines;
    int nstmts, ndynamic;       /* lignes executables, dont dynamiques */
    int nerrors, nwarnings;
    ccpc_node *body;
    ccpc_diag *diags;
    struct ccpc_arena *arena;
} ccpc_unit;

/* Analyse un fichier. buf doit rester valide jusqu'a ccpc_free.
 * Renvoie NULL si la memoire manque. */
ccpc_unit *ccpc_parse(const char *file, const char *buf, size_t len);
void ccpc_free(ccpc_unit *u);

/* Ligne (1..n) atteinte par GOTO/ label, 0 si introuvable (LANGAGE.md 6) */
int ccpc_find_label(const ccpc_unit *u, ccpc_str label);

const char *ccpc_kind_name(ccpc_kind k);
const char *ccpc_op_name(ccpc_op op);
void ccpc_dump(const ccpc_unit *u, FILE *f);

#ifdef __cplusplus
}
#endif
#endif
