#ifndef ARENA_H
#define ARENA_H

#include <string.h>

typedef struct {
    char *beg;
    char *end;
} Arena;

#define new(a, T, n) (T *)arena_alloc(a, sizeof(T), _Alignof(T), n)

void *arena_alloc(Arena *a, int size, int align, int count) {
    int total = size * count;
    a->beg += (-(long)a->beg) & (align - 1);
    void *p = a->beg;
    a->beg += total;
    return memset(p, 0, total);
}

#endif
