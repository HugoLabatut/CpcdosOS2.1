/* Allocation par blocs, liberee en une fois avec l'unite. */
#include "internal.h"
#include <stdlib.h>
#include <string.h>

#define BLOCK 32768

struct block { struct block *next; size_t used, size; };
struct ccpc_arena { struct block *head; };

ccpc_arena *ccpc_arena_new(void) { return calloc(1, sizeof(ccpc_arena)); }

void ccpc_arena_free(ccpc_arena *a)
{
    struct block *b = a ? a->head : NULL;
    while (b) {
        struct block *next = b->next;
        free(b);
        b = next;
    }
    free(a);
}

void *ccpc_alloc(ccpc_ctx *c, size_t n)
{
    const size_t head = (sizeof(struct block) + 15) & ~(size_t)15;
    struct block *b = c->arena->head;
    void *p;
    n = (n + 15) & ~(size_t)15;
    if (!b || b->size - b->used < n) {
        size_t size = n > BLOCK ? n : BLOCK;
        b = malloc(head + size);
        if (!b) longjmp(c->oom, 1);
        b->used = 0;
        b->size = size;
        b->next = c->arena->head;
        c->arena->head = b;
    }
    p = (char *)b + head + b->used;
    b->used += n;
    return memset(p, 0, n);
}
