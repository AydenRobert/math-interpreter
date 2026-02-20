#include "queue.h"
#include "arena.h"

#include <stdlib.h>
#include <string.h>

b8 queue_create(queue *s, u64 capacity, u64 stride, arena *a) {
    if (!s) {
        return false;
    }

    if (!a) {
        s->elements = malloc(stride * capacity);
    } else {
        s->elements = arena_alloc(a, stride * capacity);
    }
    if (!s->elements) {
        return false;
    }

    s->capacity = capacity;
    s->stride = stride;
    s->size = 0;
    return true;
}

b8 queue_destroy(queue *s) {
    if (!s || !s->elements) {
        return false;
    }

    free(s->elements);
    s->capacity = 0;
    s->stride = 0;
    s->size = 0;
    s->elements = 0;
    return true;
}

b8 queue_push(queue *s, void *e) {
    if (!s) {
        return false;
    }

    memcpy((u8 *)s->elements + (s->stride * s->size), e, s->stride);
    s->size++;
    return true;
}
