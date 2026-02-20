#pragma once

#include "defines.h"

typedef struct {
    u64 capacity;
    u64 size;
    void *memory;
} arena;

b8 arena_create(arena *a, u64 capacity);
void arena_destroy(arena *a);
void *arena_alloc(arena *a, u64 size);
void *arena_push(arena *a, u64 size, void *memory);
void *arena_pop(arena *a, u64 size);
