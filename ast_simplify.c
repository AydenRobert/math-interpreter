#include "ast_simplify.h"

ast_node *simplify_unary(ast_node *n, arena *a);
ast_node *simplify_binary(ast_node *n, arena *a);
ast_node *simplify_call(ast_node *n, arena *a);
ast_list *simplify_list(ast_list *n, arena *a);

ast_node *ast_simplify(ast_node *n, arena *a) {
    if (!n) {
        return 0;
    }

    switch (n->type) {
    case AST_EXPR:
        return ast_simplify(n->expr.node, a);
    case AST_NUM:
        return n;
    case AST_IDENT:
        return n;
    case AST_UNARY:
        n->unary.primary = ast_simplify(n->unary.primary, a);
        return simplify_unary(n, a);
    case AST_BINARY:
        n->binary.lhs = ast_simplify(n->binary.lhs, a);
        n->binary.rhs = ast_simplify(n->binary.rhs, a);
        return simplify_binary(n, a);
    case AST_CALL:
        n->call.args = simplify_list(n->call.args, a);
        return simplify_call(n, a);
    default:
        return 0;
    }
}

// +x = x
// --x = x
// TODO: implement recursive formula for small natural numbers
// x! -> gamma(x + 1)
ast_node *simplify_unary(ast_node *n, arena *a) { return n; }

// x ( + | - | * ) y where x, y exist in the integers can be simplified directly
// x / y where x is a multiple of y can be simplified directly
ast_node *simplify_binary(ast_node *n, arena *a) { return n; }

// simplify the arguments
ast_node *simplify_call(ast_node *n, arena *a) { return n; }

ast_list *simplify_list(ast_list *n, arena *a) {
    for (u32 i = 0; i < n->len; i++) {
        n->nodes[i] = ast_simplify(n->nodes[i], a);
    }
    return n;
}
