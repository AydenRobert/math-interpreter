#pragma once

#include "defines.h"

typedef struct {
    char *str;
    u64 len;
    u64 index;
} reader;

b8 reader_create(reader *r, char *str);
void reader_destroy(reader *r);
char reader_peek(reader *r);
char reader_consume(reader *r);
void *reader_get_cur_ptr(reader *r);
