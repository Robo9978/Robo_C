#ifndef ARENA_H
#define ARENA_H

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct Block {
    struct Block *next;
    char *beg;
    char *end;
    char data[];
} Block;

typedef struct {
    Block *current;
    int block_size;
} Arena;

typedef struct {
    Block *block;
    char *pos;
} Savepoint;

#define new(a, T, n) (T *)arena_alloc(a, sizeof(T), _Alignof(T), n)

Arena     arena_new(int block_size);
void     *arena_alloc(Arena *a, int size, int align, int count);
void      arena_reset(Arena *a);
void      arena_free(Arena *a);
Savepoint arena_save(Arena *a);
void      arena_restore(Arena *a, Savepoint s);

#ifdef ARENA_IMPLEMENTATION

static Block *block_new(int size) {
    Block *b = (Block *)malloc(sizeof(Block) + size);
    if (!b) return NULL;
    b->next = NULL;
    b->beg  = b->data;
    b->end  = b->data + size;
    return b;
}

Arena arena_new(int block_size) {
    Arena a;
    a.block_size = block_size;
    a.current    = block_new(block_size);
    return a;
}

void *arena_alloc(Arena *a, int size, int align, int count) {
    int total = size * count;
    int pad = -(uintptr_t)a->current->beg & (align - 1);
    int available = (int)(a->current->end - a->current->beg);

    if (pad + total > available) {
        int new_size = a->block_size;
        if (total > new_size) new_size = total + 64;

        Block *b = block_new(new_size);
        if (!b) return NULL;

        b->next    = a->current;
        a->current = b;
        pad = -(uintptr_t)a->current->beg & (align - 1);
    }

    a->current->beg += pad;
    void *p = a->current->beg;
    a->current->beg += total;
    return memset(p, 0, total);
}

void arena_free(Arena *a) {
    Block *b = a->current;
    while (b) {
        Block *next = b->next;
        free(b);
        b = next;
    }
    a->current = NULL;
}

void arena_reset(Arena *a) {
    Block *b = a->current;
    while (b->next) {
        Block *prev = b;
        b = b->next;
        free(prev);
    }
    a->current = b;
    b->beg = b->data;
}

Savepoint arena_save(Arena *a) {
    return (Savepoint){ a->current, a->current->beg };
}

void arena_restore(Arena *a, Savepoint s) {
    while (a->current != s.block) {
        Block *next = a->current->next;
        free(a->current);
        a->current = next;
    }
    a->current->beg = s.pos;
}

#endif
#endif
