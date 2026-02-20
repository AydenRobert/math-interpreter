#include "arena.h"
#include <stdlib.h>
#include <string.h>

b8 arena_create(arena *a, u64 capacity) {
    if (!a || !capacity) {
        return false;
    }

    // nearest power of 2
    capacity--;
    capacity |= capacity >> 1;
    capacity |= capacity >> 2;
    capacity |= capacity >> 4;
    capacity |= capacity >> 8;
    capacity |= capacity >> 16;
    capacity |= capacity >> 32;
    capacity++;

    a->memory = malloc(capacity);
    if (!a->memory) {
        return false;
    }

    a->capacity = capacity;
    a->size = 0;

    return true;
}

void arena_destroy(arena *a) {
    if (!a || !a->memory) {
        return;
    }

    free(a->memory);
    *a = (arena){0};
}

void *arena_alloc(arena *a, u64 size) {
    if (!a || !size || a->size + size > a->capacity) {
        return 0;
    }

    void *ptr = (u8 *)a->memory + a->size;
    a->size += size;
    return ptr;
}

void *arena_push(arena *a, u64 size, void *memory) {
    if (!a || !memory || !size || a->size + size > a->capacity) {
        return 0;
    }
    void *ptr = (u8 *)a->memory + a->size;
    a->size += size;
    memcpy(ptr, memory, size);
    return ptr;
}

void *arena_pop(arena *a, u64 size) {
    if (!a || !size || a->size - size < 0) {
        return 0;
    }

    a->size -= size;
    void *ptr = (u8 *)a->memory + a->size;
    return ptr;
}
