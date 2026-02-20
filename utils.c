#include "utils.h"
#include <ctype.h>

f64 atof_len(char *start, u32 len) {
    f64 a = 0;
    i32 c, e = 0;
    u32 i = 0;
    for (c = start[i]; i < len && isdigit(c); i++, c = start[i]) {
        a = a * 10 + (c - '0');
    }
    if (i < len && c == '.') {
        i++;
        for (c = start[i]; i < len && isdigit(c); i++, c = start[i]) {
            a = a * 10 + (c - '0');
            e -= 1;
        }
    }
    for (; e < 0; e++) {
        a *= 0.1;
    }
    return a;
}
