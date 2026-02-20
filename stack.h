#pragma once

#include "defines.h"

typedef struct {
    u64 capacity;
    u64 stride;
    u64 size;
    void *elements;
} stack;

b8 stack_create(stack *s, u64 capacity, u64 stride);
b8 stack_destroy(stack *s);
b8 stack_push(stack *s, void *e);
b8 stack_pop(stack *s, void *e);
b8 stack_peek(stack *s, void *e);
