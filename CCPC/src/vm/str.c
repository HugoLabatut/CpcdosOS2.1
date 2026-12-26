/* Chaines extensibles et equivalents VAL/STR de FreeBASIC. */
#include "vm.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

int ccpvm_reserve(ccpvm_buf *b, int n)
{
    char *p;
    int cap = b->cap ? b->cap : 64;
    if (n < b->cap) return 1;
    while (cap <= n) {
        if (cap > 0x3fffffff) return 0;
        cap *= 2;
    }
    p = realloc(b->p, (size_t)cap);
    if (!p) return 0;
    b->p = p;
    b->cap = cap;
    return 1;
}

int ccpvm_puts(ccpvm_buf *b, const char *s, int n)
{
    if (n < 0) n = (int)strlen(s);
    if (!ccpvm_reserve(b, b->n + n)) return 0;
    if (n) memcpy(b->p + b->n, s, (size_t)n);
    b->n += n;
    b->p[b->n] = 0;
    return 1;
}

int ccpvm_assign(ccpvm_buf *b, const char *s, int n) { b->n = 0; return ccpvm_puts(b, s, n); }

/* Remplace [at, at+del[ par s ; s ne doit pas pointer dans b */
int ccpvm_splice(ccpvm_buf *b, int at, int del, const char *s, int n)
{
    if (!ccpvm_reserve(b, b->n - del + n)) return 0;
    memmove(b->p + at + n, b->p + at + del, (size_t)(b->n - at - del));
    if (n) memcpy(b->p + at, s, (size_t)n);
    b->n += n - del;
    b->p[b->n] = 0;
    return 1;
}

double ccpvm_val(const char *s, int n)
{
    char tmp[64];
    int i = 0, k = 0, digits = 0;
    if (prim_int(s, n, &i)) return i;
    i = 0;
    while (i < n && (s[i] == ' ' || s[i] == '\t' || s[i] == '\r' || s[i] == '\n')) i++;
    if (i < n && s[i] == '&') {
        int base = 0;
        double v = 0;
        if (++i < n) switch (s[i]) {
            case 'h': case 'H': base = 16; i++; break;
            case 'b': case 'B': base = 2; i++; break;
            case 'o': case 'O': i++; /* fallthrough */
            default: base = 8;
        }
        for (; i < n; i++) {
            int c = ccpc_upper(s[i]), d = c >= '0' && c <= '9' ? c - '0' : c >= 'A' && c <= 'F' ? c - 55 : 99;
            if (d >= base) break;
            v = v * base + d;
        }
        return v;
    }
    if (i < n && (s[i] == '-' || s[i] == '+')) tmp[k++] = s[i++];
    if (n - i >= 3 && (s[i] < '0' || s[i] > '9')) {
        /* Comme strtod : VAL("infos") vaut l'infini */
        ccpc_str w;
        w.p = s + i;
        w.n = 3;
        if (!ccpc_index(w, "INF")) return k && tmp[0] == '-' ? -HUGE_VAL : HUGE_VAL;
        if (!ccpc_index(w, "NAN")) return HUGE_VAL - HUGE_VAL;
    }
    for (; i < n && k < 48; i++) {
        if (s[i] >= '0' && s[i] <= '9') digits++;
        else if (s[i] != '.' || memchr(tmp, '.', (size_t)k)) break;
        tmp[k++] = s[i];
    }
    if (!digits) return 0;
    /* Au-dela de 48 chiffres seule la grandeur compte */
    {
        int extra = 0;
        if (k == 48 && !memchr(tmp, '.', (size_t)k))
            for (; i < n && s[i] >= '0' && s[i] <= '9'; i++) extra++;
        else
            for (; i < n && s[i] >= '0' && s[i] <= '9'; i++) ;
        if (i < n && (s[i] == 'e' || s[i] == 'E' || s[i] == 'd' || s[i] == 'D')) {
            int j = i + 1, neg = 0, e = 0;
            if (j < n && (s[j] == '-' || s[j] == '+')) neg = s[j++] == '-';
            if (j < n && s[j] >= '0' && s[j] <= '9') {
                for (; j < n && s[j] >= '0' && s[j] <= '9'; j++) if (e < 9999) e = e * 10 + s[j] - '0';
                extra += neg ? -e : e;
            }
        }
        if (extra) k += sprintf(tmp + k, "e%d", extra);
    }
    tmp[k] = 0;
    return strtod(tmp, NULL);
}

int ccpvm_str(double v, char out[32])
{
    long i;
    if (v > -1e9 && v < 1e9 && v == (double)(i = (long)v) /* -0 s'ecrit 0 */) {
        /* Entiers : meme texte que %g, sans passer par printf */
        char tmp[12];
        int n = 0, k = 0;
        unsigned long u = i < 0 ? 0UL - (unsigned long)i : (unsigned long)i;
        do tmp[n++] = (char)('0' + u % 10); while (u /= 10);
        if (i < 0) out[k++] = '-';
        while (n) out[k++] = tmp[--n];
        out[k] = 0;
        return k;
    }
    if (v != v) return sprintf(out, "NaN");
    if (v - v != 0) return sprintf(out, v > 0 ? "Inf" : "-Inf");
    return sprintf(out, "%.16g", v);
}
