#pragma once

#include "arena.h"
#include "defines.h"

typedef struct {
    u64 capacity;
    u64 stride;
    u64 size;
    void *elements;
} queue;

b8 queue_create(queue *s, u64 capacity, u64 stride, arena *a);
b8 queue_destroy(queue *s);
b8 queue_push(queue *s, void *e);
