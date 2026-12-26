/* Representation textuelle de l'arbre, stable pour les tests de reference. */
#include "internal.h"

static const char *const kinds[CCPC_N_KINDS] = {
    "cmd", "set", "setrange", "inc", "dec", "setopt", "goto", "label", "if", "function",
    "declare", "return", "stop", "exe", "block", "prop", "create", "call", "eval", "unknown"
};
static const char *const opnames[] = {
    "!~=", "!<=", "!>=", "!>", "!<", "~=", ">", "<", "<=", ">=", "==", "!="
};

const char *ccpc_kind_name(ccpc_kind k) { return kinds[k]; }
const char *ccpc_op_name(ccpc_op op) { return opnames[op]; }

static void text(ccpc_str s, FILE *f)
{
    int i;
    for (i = 0; i < s.n; i++) {
        unsigned char ch = (unsigned char)s.p[i];
        if (ch < 32 || ch >= 127 || ch == '\\' || ch == '\'') fprintf(f, "\\x%02x", ch);
        else fputc(ch, f);
    }
}

static void tpl(const ccpc_tpl *t, FILE *f)
{
    const ccpc_part *p;
    int i;
    if (!t->parts) fputs("''", f);
    for (p = t->parts; p; p = p->next) {
        if (p != t->parts) fputs(" . ", f);
        if (p->kind == CCPC_P_CALC) {
            fputs("calc(", f);
            tpl(p->args, f);
            fputc(')', f);
            continue;
        }
        fputs(p->kind == CCPC_P_LIT ? "'" : p->kind == CCPC_P_VAR ? "$" : "call ", f);
        text(p->text, f);
        if (p->kind == CCPC_P_LIT) fputc('\'', f);
        if (p->kind == CCPC_P_CALL) {
            fputc('(', f);
            for (i = 0; i < p->nargs; i++) { if (i) fputs(", ", f); tpl(&p->args[i], f); }
            fputc(')', f);
        }
    }
}

static void nodes(const ccpc_node *n, int depth, FILE *f)
{
    static const char *const exe[] = { "tail", "return", "thread" };
    static const struct { unsigned bit; const char *name; } flags[] = {
        { CCPC_NO_VAR, "no-var" }, { CCPC_NO_FN, "no-fn" }, { CCPC_PAUSE, "pause" },
        { CCPC_SAMEID, "sameid" }, { CCPC_HOIST, "hoist" }, { CCPC_GUARD, "guard" }
    };
    size_t k;
    int i;
    for (; n; n = n->next) {
        fprintf(f, "%4d %*s%s", n->line, depth * 2, "", kinds[n->kind]);
        if (n->kind == CCPC_N_CMD || n->kind == CCPC_N_GUIBLOCK || n->kind == CCPC_N_PROP)
            fprintf(f, " %s", n->cmd->id);
        if (n->kind == CCPC_N_EXE) fprintf(f, " %s", exe[n->mode]);
        if (n->b.parts && n->kind != CCPC_N_IF) { fputc(' ', f); tpl(&n->b, f); }
        else if (n->name.n) { fputc(' ', f); text(n->name, f); }
        if (n->kind == CCPC_N_FUNC || n->kind == CCPC_N_DECLARE) {
            fputc('(', f);
            for (i = 0; i < n->nparams; i++) { if (i) fputs(", ", f); text(n->params[i], f); }
            fputc(')', f);
            if (n->kind == CCPC_N_DECLARE) fprintf(f, " level %d", n->level);
        }
        if (n->kind == CCPC_N_SET || n->kind == CCPC_N_SETRANGE) fputs(" =", f);
        if (n->a.src.p && n->kind != CCPC_N_GOTO) { fputc(' ', f); tpl(&n->a, f); }
        if (n->kind == CCPC_N_IF) { fprintf(f, " %s ", opnames[n->op]); tpl(&n->b, f); }
        if (n->capture.n) {
            fputs(n->flags & CCPC_CAPFILE ? " ->file " : " ->", f);
            text(n->capture, f);
        }
        for (k = 0; k < sizeof flags / sizeof *flags; k++)
            if (n->flags & flags[k].bit) fprintf(f, " [%s]", flags[k].name);
        fputc('\n', f);
        nodes(n->body, depth + 1, f);
        if (n->orelse) {
            fprintf(f, "     %*selse\n", depth * 2, "");
            nodes(n->orelse, depth + 1, f);
        }
    }
}

void ccpc_dump(const ccpc_unit *u, FILE *f) { nodes(u->body, 0, f); }
