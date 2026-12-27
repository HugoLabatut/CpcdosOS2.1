/* Pont entre le noyau et la VM.
 *   ccpc_k_* : fonctions de la VM appelees par le noyau	(CCPC/src/kernel/glue.c)
 *   ccpc_h_* : fonctions du noyau appelees par la VM	(OS2.1/Cpcdos/CpcdosCP/CCPC.cpp)
 * Les cles Cpcdos sont des "double" de 36 bits. Le parametre out se remplit avec
 * ccpc_k_put(). Les chaines rendues valent jusqu'au prochain appel. */
#ifndef CCPCK_H
#define CCPCK_H

#ifdef __cplusplus
extern "C" {
#endif

int ccpc_k_init(void);
void ccpc_k_put(void *out, const char *s, int n);

/* Executer les parametres d'un EXE/. NULL : a faire par le noyau (programme, thread, fonction CPC.*) */
const char *ccpc_k_exe(const char *param, double key, int level, int same_key, int p1, const char *p2);
void ccpc_k_trace(int mode);

/* Variables */
int ccpc_k_set(const char *name, const char *val, int len, int level, double key);
int ccpc_k_get(const char *name, int level, double key, const char **out);     /* taille, -1 : absente */
int ccpc_k_delete(const char *name, int level, double key);
int ccpc_k_level(const char *name, double key);
int ccpc_k_nth(int level, int n, const char **name);                           /* taille, -1 a la fin */

/* Copie de la table des fonctions du noyau */
void ccpc_k_declare(int index, const char *name, int argc, int level, const char *src);

int ccpc_k_tick(void);                      /* battements d'horloge du BIOS (55 ms) */

/* Commande confiee au noyau : la ligne est deja substituee, calculee, tracee et
 * la commande reconnue. word vaut l'espace qui suit @variable, ou 0. */
typedef struct {
    const char *line;
    int cmd;                    /* index de commands.def */
    const char *name;           /* mot-cle reconnu, francais ou anglais */
    int french, word;
    int pause, same_id;         /* options \#PAUSE et \#SAMEID */
    double key;
    int level, p1;
    const char *p2;
} ccpc_h_command;
void ccpc_h_syscall(const ccpc_h_command *c, void *out);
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

#ifdef __cplusplus
}
#endif
#endif
