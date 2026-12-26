/* ccpc : outil en ligne de commande : analyse, ou execution avec "run". */
#include "ccpc.h"
#include <stdlib.h>
#include <string.h>

int ccpc_run(int argc, char **argv);        /* run.c */

static char *read_file(const char *path, size_t *len)
{
    FILE *f = fopen(path, "rb");
    char *buf = NULL;
    long n;
    if (!f) return NULL;
    if (!fseek(f, 0, SEEK_END) && (n = ftell(f)) >= 0 && !fseek(f, 0, SEEK_SET) &&
        (buf = malloc((size_t)n + 1)) != NULL) {
        *len = fread(buf, 1, (size_t)n, f);
        if (*len != (size_t)n) { free(buf); buf = NULL; }
    }
    fclose(f);
    return buf;
}

static void list_dynamic(const char *file, const ccpc_node *n)
{
    for (; n; n = n->next) {
        if (n->kind == CCPC_N_EVAL)
            printf("%s:%d: ligne dynamique : %.*s\n", file, n->line, n->a.src.n, n->a.src.p);
        list_dynamic(file, n->body);
        list_dynamic(file, n->orelse);
    }
}

/* Lignes telles que lues par EXE/, avec le mot-cle reconnu : sert a comparer
 * l'analyse aux traces du noyau (tests/run.py) */
static void list_lines(const ccpc_unit *u)
{
    int i, k, len;
    for (i = 0; i < u->nlines; i++) {
        ccpc_str t = u->lines[i].text, w = t;
        const ccpc_cmd *c;
        for (w.n = 0; w.n < t.n && t.p[w.n] != ' '; w.n++) ;
        if (t.n && t.p[0] == '@' && w.n < t.n)
            for (w.n++; w.n < t.n && t.p[w.n] != ' '; w.n++) ;
        c = u->lines[i].ignored ? NULL : ccpc_find_cmd(w, &len);
        printf("%d\t%d\t%s\t%s\t", i + 1, u->lines[i].ignored, c ? c->en : "", c ? c->fr : "");
        for (k = 0; k < t.n; k++)
            if (t.p[k] == '\t') fputs("\\t", stdout);
            else if (t.p[k] == '\r') fputs("\\r", stdout);
            else if (t.p[k] == '\n') fputs("\\n", stdout);
            else putchar(t.p[k]);
        putchar('\n');
    }
}

int main(int argc, char **argv)
{
    int i, dump = 0, stats = 0, quiet = 0, dyn = 0, lines = 0, status = 0, files = 0;
    long stmts = 0, dynamic = 0, errors = 0, warnings = 0;
    if (argc > 1 && !strcmp(argv[1], "run")) return ccpc_run(argc - 2, argv + 2);
    for (i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--dump-ast")) dump = 1;
        else if (!strcmp(argv[i], "--stats")) stats = 1;
        else if (!strcmp(argv[i], "--lines")) lines = 1;
        else if (!strcmp(argv[i], "-q")) quiet = 1;
        else if (!strcmp(argv[i], "-Wdynamic")) dyn = 1;
        else if (argv[i][0] == '-') { files = 0; break; }
        else files++;
    }
    if (!files) {
        fputs("usage : ccpc [--dump-ast] [--lines] [--stats] [-q] [-Wdynamic] fichier.CPC...\n"
              "        ccpc run ... : executer (ccpc run pour l'aide)\n"
              "  code de retour : 0 correct, 1 erreurs dans un script, 2 echec de lecture\n", stderr);
        return 2;
    }
    for (i = 1; i < argc; i++) {
        size_t len;
        char *buf;
        ccpc_unit *u;
        const ccpc_diag *d;
        if (argv[i][0] == '-') continue;
        buf = read_file(argv[i], &len);
        u = buf ? ccpc_parse(argv[i], buf, len) : NULL;
        if (!u) {
            fprintf(stderr, "ccpc : lecture impossible : %s\n", argv[i]);
            free(buf);
            status = 2;
            continue;
        }
        if (!quiet)
            for (d = u->diags; d; d = d->next)
                fprintf(stderr, "%s:%d: %s: %s\n", argv[i], d->line, d->error ? "erreur" : "attention", d->msg);
        if (dump) ccpc_dump(u, stdout);
        if (lines) list_lines(u);
        if (dyn) list_dynamic(argv[i], u->body);
        if (u->nerrors && !status) status = 1;
        stmts += u->nstmts;
        dynamic += u->ndynamic;
        errors += u->nerrors;
        warnings += u->nwarnings;
        ccpc_free(u);
        free(buf);
    }
    if (stats)
        printf("%d fichiers, %ld instructions, %ld dynamiques, %ld erreurs, %ld avertissements\n",
               files, stmts, dynamic, errors, warnings);
    return status;
}
