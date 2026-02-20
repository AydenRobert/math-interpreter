#include "stack.h"

#include <stdlib.h>
#include <string.h>

b8 stack_create(stack *s, u64 capacity, u64 stride) {
    if (!s) {
        return false;
    }

    s->elements = malloc(stride * capacity);
    if (!s->elements) {
        return false;
    }

    s->capacity = capacity;
    s->stride = stride;
    s->size = 0;
    return true;
}

b8 stack_destroy(stack *s) {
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

b8 stack_push(stack *s, void *e) {
    if (!s) {
        return false;
    }

    memcpy((u8 *)s->elements + (s->stride * s->size), e, s->stride);
    s->size++;
    return true;
}

b8 stack_pop(stack *s, void *e) {
    if (!s || !s->size) {
        e = 0;
        return false;
    }

    s->size--;
    if (e) {
        memcpy(e, (u8 *)s->elements + (s->stride * s->size), s->stride);
    }
    return true;
}

b8 stack_peek(stack *s, void *e) {
    if (!s || !s->size) {
        e = 0;
        return false;
    }

    if (e) {
        memcpy(e, (u8 *)s->elements + (s->stride * (s->size - 1)), s->stride);
    }
    return true;
}
