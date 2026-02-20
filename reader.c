#include "reader.h"
#include <string.h>

b8 reader_create(reader *r, char *str) {
    if (!r || !str) {
        return false;
    }
    r->str = str;
    r->len = strlen(str);
    r->index = 0;
    return true;
}

void reader_destroy(reader *r) {
    if (!r) {
        return;
    }
    r->str = 0;
    r->len = 0;
    r->index = 0;
}

char reader_peek(reader *r) { return *(r->str + r->index); }

char reader_consume(reader *r) {
    char c = reader_peek(r);
    if (c) {
        r->index++;
    }
    return c;
}

void *reader_get_cur_ptr(reader *r) {
    return r->str + r->index;
}
