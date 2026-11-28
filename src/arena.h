#include "types.h"
#include <stdlib.h>
#include <stdbool.h>

#ifndef ARENA_H
#define ARENA_H

#define KiB(n) (n << 10)
#define MiB(n) (n << 20)
#define GiB(n) (n << 30)
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define ALIGNOF(type) (offsetof(struct{char c; type t;}, t))
#define ALIGN_UP(v, a) ((((v) + (a) - 1) / (a)) * (a))

typedef struct {
    u64 position;
    u64 capacity;
    u8* data;
} mem_arena;

static inline mem_arena arena_new(u64 capacity) {
    return (mem_arena){
        .position = 0,
        .capacity = capacity,
        .data = (u8*)malloc(capacity),
    };
}

static inline void arena_free(mem_arena* arena) {
    if (!arena) return;
    free(arena->data);
    *arena = (mem_arena){0};
}

static inline void* arena_push(mem_arena* arena, u64 size, u64 alignment) {
    if (!arena || !arena->data || !alignment || !size) return NULL;
    
    u64 aligned_pos = ALIGN_UP(arena->position, alignment);
    u64 new_pos = aligned_pos + size;

    if (new_pos > arena->capacity) return NULL;

    void* block = (void*)&arena->data[aligned_pos];
    
    arena->position = new_pos;

    return block;
}

static inline void* arena_push_array(mem_arena* arena, u64 size, u64 count, u64 alignment) {
    return arena_push(arena, size * count, alignment);
}

#endif