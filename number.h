#include "defines.h"
#include "types.h"

// Types of numbers to represent:
// Integers
// Scientific Notation
// Scientific Notation * Arbitrary constant -> Should I distinguish out pi as a
// separate number "type"?

// Ways of writing:
// Integer (3)
// Decimal (3.14)
// Scientific Notation (3.14 * 10^5)
// e notation (3.14e5)
// Radian (4pi)

typedef struct {
    str_span str;
} number;
