#include "ast.h"

#include <math.h>
#include <stdio.h>

ast_node *simplify_unary(ast_node *n, arena *a);
ast_node *simplify_binary(ast_node *n, arena *a);
ast_node *simplify_call(ast_node *n, arena *a);
ast_list *simplify_list(ast_list *n, arena *a);

ast_node *calculate_binary(ast_node *n, arena *a);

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

ast_node *simplify_unary(ast_node *n, arena *a) {
    if (n->unary.op == UNARY_OP_POS) {
        n = n->unary.primary;
    }

    if (n->unary.op == UNARY_OP_FACT && n->unary.primary->type == AST_NUM) {
        n = n->unary.primary;
        n->num.val = tgamma(n->num.val + 1);
    }

    return n;
}

ast_node *simplify_binary(ast_node *n, arena *a) {
    // assuming all unary pos have been simplified out
    if (n->binary.op == BINARY_OP_ADD || n->binary.op == BINARY_OP_SUB) {
        if (n->binary.lhs->type == AST_UNARY &&
            n->binary.rhs->type != AST_UNARY) {
            ast_node *temp = n->binary.rhs;
            n->binary.rhs = n->binary.lhs;
            n->binary.lhs = temp;
        }

        if (n->binary.rhs->type == AST_UNARY) {
            n->binary.op =
                n->binary.op == BINARY_OP_ADD ? BINARY_OP_SUB : BINARY_OP_ADD;
            n->binary.rhs = n->binary.rhs->unary.primary;
        }
    }

    if (n->binary.lhs->type == AST_NUM && n->binary.rhs->type == AST_NUM) {
        n = calculate_binary(n, a);
    }

    return n;
}

ast_node *simplify_call(ast_node *n, arena *a) { return n; }

ast_list *simplify_list(ast_list *n, arena *a) {
    for (u32 i = 0; i < n->len; i++) {
        n->nodes[i] = ast_simplify(n->nodes[i], a);
    }
    return n;
}

ast_node *calculate_binary(ast_node *n, arena *a) {
    f64 num1 = n->binary.lhs->num.val, num2 = n->binary.rhs->num.val;
    binary_op op = n->binary.op;
    n = n->binary.lhs;
    switch (op) {
    case BINARY_OP_ADD:
        n->num.val = num1 + num2;
        break;
    case BINARY_OP_SUB:
        n->num.val = num1 - num2;
        break;
    case BINARY_OP_MUL:
        n->num.val = num1 * num2;
        break;
    case BINARY_OP_DIV:
        n->num.val = num1 / num2;
        break;
    case BINARY_OP_POW:
        n->num.val = pow(num1, num2);
        break;
    default:
        break;
    }

    return n;
}

// PRINT
void print_indent(u32 in);

char *unary_to_str(unary_op op);
char *binary_to_str(binary_op op);

// AST_EXPR,
// AST_NUM,
// AST_IDENT,
// AST_UNARY,
// AST_BINARY,
// AST_CALL,
void print_expr(ast_node *n, u32 in);
void print_num(ast_node *n, u32 in);
void print_ident(ast_node *n, u32 in);
void print_unary(ast_node *n, u32 in);
void print_binary(ast_node *n, u32 in);
void print_call(ast_node *n, u32 in);
void print_list(ast_list *n, u32 in);

void print_ast(ast_node *n) { print_expr(n, 0); }

void print_indent(u32 in) {
    for (u32 i = 0; i < in; i++) {
        printf("  ");
    }
}

char *unary_to_str(unary_op op) {
    switch (op) {
    case UNARY_OP_NONE:
        return "None";
    case UNARY_OP_POS:
        return "Positive";
    case UNARY_OP_NEG:
        return "Negative";
    case UNARY_OP_FACT:
        return "Factorial";
    }
}

char *binary_to_str(binary_op op) {
    switch (op) {
    case BINARY_OP_NONE:
        return "None";
    case BINARY_OP_ADD:
        return "Add";
    case BINARY_OP_SUB:
        return "Subtract";
    case BINARY_OP_MUL:
        return "Multiply";
    case BINARY_OP_DIV:
        return "Divid";
    case BINARY_OP_POW:
        return "Power";
    }
}

void print_expr(ast_node *n, u32 in) {
    if (in >= 100) {
        return;
    }

    switch (n->type) {
    case AST_EXPR:
        print_expr(n, in);
        return;
    case AST_NUM:
        print_num(n, in);
        return;
    case AST_IDENT:
        print_ident(n, in);
        return;
    case AST_UNARY:
        print_unary(n, in);
        return;
    case AST_BINARY:
        print_binary(n, in);
        return;
    case AST_CALL:
        print_call(n, in);
        return;
    case AST_NONE:
    case AST_MAX:
        return;
    }
}

void print_num(ast_node *n, u32 in) {
    print_indent(in);
    printf("NUM: %f\n", n->num.val);
}

void print_ident(ast_node *n, u32 in) {
    print_indent(in);
    printf("IDENT: %.*s\n", (i32)n->ident.name.len, n->ident.name.start);
}

void print_unary(ast_node *n, u32 in) {
    print_indent(in);
    printf("UNARY: %s\n", unary_to_str(n->unary.op));
    print_expr(n->unary.primary, in + 1);
}

void print_binary(ast_node *n, u32 in) {
    print_indent(in);
    printf("BINARY: %s\n", binary_to_str(n->binary.op));
    print_indent(in);
    printf("LHS:\n");
    print_expr(n->binary.lhs, in + 1);
    print_indent(in);
    printf("RHS:\n");
    print_expr(n->binary.rhs, in + 1);
}

void print_call(ast_node *n, u32 in) {
    print_indent(in);
    printf("CALL:\n");
    print_ident(n->call.callee, in + 1);
    print_indent(in);
    printf("ARGS:\n");
    print_list(n->call.args, in + 1);
}

void print_list(ast_list *n, u32 in) {
    for (u32 i = 0; i < n->len; i++) {
        print_expr(n->nodes[i], in);
    }
}
