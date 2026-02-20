#include "arena.h"
#include "ast.h"
#include "parser.h"
#include "token.h"
#include <stdio.h>

int main(void) {
    char str[] = "(1.23+3!)sin(+3)";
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

    p.base_node = ast_simplify(p.base_node, &a);

    printf("\n");
    print_ast(p.base_node);

    return 0;
}
