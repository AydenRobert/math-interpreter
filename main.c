#include "arena.h"
#include "ast.h"
#include "parser.h"
#include "token.h"
#include <stdio.h>

int main(void) {
    char str[] = "x + y = (1 * 4)sin(3)";
    printf("STRING: %s\n\n", str);

    arena a = {0};
    arena_create(&a, 1024 * 1024);
    tokenizer tok = {0};
    tokenizer_create(&tok, 100, &a);

    tokenizer_tokenize(&tok, str);

    print_tokens(tok.tokens.elements, tok.tokens.size);

    printf("\n");

    parser p = {0};
    parser_create(&p, &a);
    parser_parse(&p, &tok);

    print_ast(p.base_node);

    // Steps
    // 1 -> Simplify i.e. 1 - 1 = 0 or 1 + 0 = 1 -> basic identities
    // 2 -> Flatten i.e. ADD(x, SUB(y, z)) = ADD(x, y, -z)
    // 3 -> Simplify again
    // 4 -> Function resolution -> Collecting all symbols, resolving known
    // symbols
    // 5 -> Function Simplification -> sin(pi) = 0
    // 6 -> Number collection -> MUL(NUM(3), NUM(pi)) = NUM(3pi) -> turn to
    // internal number representation

    return 0;
}
