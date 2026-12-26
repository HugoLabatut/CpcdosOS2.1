/* Variables : table de hachage des noms, puis courte liste par nom.
 * Regles de portee : Gest_variables_Verif/ENREG/LIRE (LANGAGE.md 4.3). */
#include "vm.h"
#include <stdlib.h>
#include <string.h>

/* Les valeurs courtes sont presque toutes les valeurs : elles viennent d'une
 * reserve, sans passer par malloc. Pas avec ASan, qui doit voir chaque bloc. */
#if defined(__SANITIZE_ADDRESS__) || defined(CCP_NO_POOL)
#define RS_SMALL -1
#else
#define RS_SMALL 21
#endif
#define RS_BLOCK 64
typedef union small { union small *next; char room[sizeof(rstr) + (RS_SMALL > 0 ? RS_SMALL : 0)]; int align; } small;
static small *pool;

rstr *rs_alloc(int n)
{
    rstr *s;
    if (n <= RS_SMALL) {
        if (!pool) {
            small *b = malloc(RS_BLOCK * sizeof *b);
            int i;
            if (!b) return NULL;
            for (i = 0; i < RS_BLOCK; i++) { b[i].next = pool; pool = b + i; }
        }
        s = (rstr *)pool;
        pool = pool->next;
    } else {
        s = malloc(sizeof *s + (size_t)n);
        if (!s) return NULL;
    }
    s->ref = 1;
    s->n = n;
    s->scanned = 0;
    s->traits = 0;
    return s;
}

rstr *rs_new(const char *p, int n)
{
    rstr *s = rs_alloc(n);
    if (!s) return NULL;
    if (n) memcpy(s->p, p, (size_t)n);
    s->p[n] = 0;
    return s;
}

/* Derniere reference partie */
void rs_drop(rstr *s)
{
    if (s->n <= RS_SMALL) {
        small *b = (small *)s;
        b->next = pool;
        pool = b;
    } else {
        free(s);
    }
}

unsigned rs_traits(rstr *s)
{
    unsigned t = 0;
    int i;
    if (s->scanned) return s->traits;
    if (!s->n) t |= T_EMPTY;
    else if (s->p[s->n - 1] == '\\') t |= T_SLASH;
    for (i = 0; i < s->n; i++) {
        int c = (unsigned char)s->p[i], d;
        if ((unsigned)c - '0' < 10u || (unsigned)(c | 32) - 'a' < 26u || c == '_' || c == '-') continue;
        d = i + 1 < s->n ? s->p[i + 1] : 0;
        if (c != '.' || d == '.') t |= T_NAME;
        switch (c) {
        case '%': t |= T_PCT; break;
        case '"': case ':': t |= T_COND; break;
        case ' ': if (d && strchr("=!N<>~", d)) t |= T_COND; break;
        case '=': case '<': case '>': case '~': if (i == 0 || d == 0) t |= T_COND; break;
        case '#': if (d == '#') t |= T_META; break;
        case '\\': if (d == '#') t |= T_META; break;
        case '/':
            d = ccpc_upper(d);
            if (d == 'C' && i + 2 < s->n && s->p[i + 2] == '(') t |= T_CALC;
            if (d == 'F' && i + 2 < s->n && s->p[i + 2] == ':') t |= T_META;
            break;
        }
    }
    if (s->n && ccpc_upper(s->p[0]) == 'C' && (s->n == 1 || s->p[1] == '(')) t |= T_CSTART;
    /* Un mot-cle peut aussi se former a la jointure : "/C" suivi de "(" */
    if (s->n && strchr("/\\#", s->p[s->n - 1])) t |= T_META;
    if (s->n > 1 && s->p[s->n - 2] == '/') t |= T_META;
    s->traits = (unsigned char)t;
    s->scanned = 1;
    return t;
}

int vars_init(vars *v)
{
    v->size = 256;
    v->count = 0;
    v->tab = calloc(v->size, sizeof *v->tab);
    return v->tab != NULL;
}

static void var_unlink(var *x)
{
    var **p = &x->sym->vars;
    while (*p != x) p = &(*p)->next;
    *p = x->next;
    if (x->sprev) {
        *x->sprev = x->snext;
        if (x->snext) x->snext->sprev = x->sprev;
    }
    rs_free(x->val);
    free(x);
}

void vars_free(vars *v)
{
    unsigned i;
    for (i = 0; i < v->size && v->tab; i++) {
        sym *s = v->tab[i];
        while (s) {
            sym *next = s->hnext;
            while (s->vars) var_unlink(s->vars);
            free(s);
            s = next;
        }
    }
    free(v->tab);
}

sym *vars_sym(vars *v, const char *p, int n)
{
    unsigned h = 2166136261u;
    sym *s;
    int i;
    for (i = 0; i < n; i++) h = (h ^ (unsigned char)ccpc_upper(p[i])) * 16777619u;
    for (s = v->tab[h % v->size]; s; s = s->hnext) {
        if (s->hash != h || s->n != n) continue;
        for (i = 0; i < n && s->p[i] == (char)ccpc_upper(p[i]); i++) ;
        if (i == n) return s;
    }
    if (v->count > v->size * 2) {
        unsigned size = v->size * 4, k;
        sym **tab = calloc(size, sizeof *tab);
        if (tab) {
            for (k = 0; k < v->size; k++)
                while ((s = v->tab[k]) != NULL) {
                    v->tab[k] = s->hnext;
                    s->hnext = tab[s->hash % size];
                    tab[s->hash % size] = s;
                }
            free(v->tab);
            v->tab = tab;
            v->size = size;
        }
    }
    s = malloc(sizeof *s + (size_t)n);
    if (!s) return NULL;
    s->vars = NULL;
    s->hash = h;
    s->n = n;
    for (i = 0; i < n; i++) s->p[i] = (char)ccpc_upper(p[i]);
    s->p[n] = 0;
    s->hnext = v->tab[h % v->size];
    v->tab[h % v->size] = s;
    v->count++;
    return s;
}

static int same(const var *x, const ccpvm_key *k)
{
    if (x->key.kernel != k->kernel) return 0;
    if (x->level <= 4 && x->key.os != k->os) return 0;
    if (x->level <= 3 && x->key.user != k->user) return 0;
    return x->level > 2 || (x->key.pid == k->pid && x->key.tid == k->tid);
}

/* Le niveau le plus global l'emporte : 5 -> 1 */
static var *find(sym *s, const ccpvm_key *k)
{
    var *x, *best = NULL;
    for (x = s->vars; x; x = x->next)
        if ((!best || x->level > best->level) && same(x, k)) best = x;
    return best;
}

rstr *vars_get(sym *s, int level, const ccpvm_key *k)
{
    var *x = find(s, k);
    /* Une variable plus locale que le niveau courant est invisible */
    return x && x->level >= level ? x->val : NULL;
}

/* Compteur ordinaire : entier positif sans zero de tete, dont seul le dernier
 * chiffre change. Les traits d'une suite de chiffres ne changent pas non plus. */
int vars_step(sym *s, const ccpvm_key *k, int by)
{
    var *x = find(s, k);
    rstr *v;
    char *last;
    int i;
    if (!x || x->level < 2) return 0;
    v = x->val;
    if (v->ref != 1 || !prim_int(v->p, v->n, &i) || (v->p[0] == '0' && v->n > 1)) return 0;
    last = &v->p[v->n - 1];
    if (*last == (by > 0 ? '9' : '0')) return 0;     /* retenue */
    *last = (char)(*last + by);
    return 1;
}

int vars_set(sym *s, rstr *val, int level, scope *sc)
{
    var *x = find(s, &sc->key);
    if (x) {
        rs_free(x->val);
        x->val = val;
        return x->level;
    }
    x = calloc(1, sizeof *x);
    if (!x) { rs_free(val); return 0; }
    x->sym = s;
    x->val = val;
    x->level = level;
    x->key = sc->key;
    x->next = s->vars;
    s->vars = x;
    if (level <= 2) {
        x->snext = sc->vars;
        x->sprev = &sc->vars;
        if (sc->vars) sc->vars->sprev = &x->snext;
        sc->vars = x;
    }
    return level;
}

void vars_delete(sym *s, int level, const ccpvm_key *k, int *found)
{
    var *x = find(s, k);
    *found = x != NULL;
    /* Bogue d'origine : l'index trouve a un autre niveau sert a effacer une
     * case du niveau courant, sans rapport. La variable visee survit ; la
     * destruction de l'autre, qui depend de l'historique du noyau, n'est pas
     * reproduite. */
    if (x && x->level == level) var_unlink(x);
}

int vars_level(sym *s, const ccpvm_key *k)
{
    var *x = find(s, k);
    return x ? x->level : 0;
}

scope *scope_new(const ccpvm_key *k)
{
    scope *s = calloc(1, sizeof *s);
    if (s) { s->ref = 1; s->key = *k; }
    return s;
}

void scope_release(scope *s)
{
    if (!s || --s->ref) return;
    if (s->slot) *s->slot = s->keep ? KEPT : NULL;
    while (s->vars) {
        var *x = s->vars;
        if (s->keep) {              /* la variable reste, sans proprietaire */
            s->vars = x->snext;
            x->sprev = NULL;
            x->snext = NULL;
            if (s->vars) s->vars->sprev = &s->vars;
        } else {
            var_unlink(x);
        }
    }
    free(s);
}
