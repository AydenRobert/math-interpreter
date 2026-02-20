#pragma once

#include "arena.h"
#include "defines.h"

typedef struct ast_node ast_node;

typedef enum {
    AST_NONE,
    AST_EXPR,
    AST_NUM,
    AST_IDENT,
    AST_UNARY,
    AST_BINARY,
    AST_CALL,
    AST_MAX,
} ast_type;

typedef enum {
    UNARY_OP_NONE,
    UNARY_OP_POS,
    UNARY_OP_NEG,
    UNARY_OP_FACT,
} unary_op;

typedef enum {
    BINARY_OP_NONE,
    BINARY_OP_ADD,
    BINARY_OP_SUB,
    BINARY_OP_MUL,
    BINARY_OP_DIV,
    BINARY_OP_POW,
} binary_op;

typedef struct {
    char *start;
    u32 len;
} str_span;

typedef struct {
    ast_node **nodes;
    u32 len;
} ast_list;

struct ast_node {
    ast_type type;
    union {
        struct {
            ast_node *node;
        } expr;
        struct {
            f64 val;
        } num;
        struct {
            str_span name;
        } ident;
        struct {
            unary_op op;
            ast_node *primary;
        } unary;
        struct {
            binary_op op;
            ast_node *lhs;
            ast_node *rhs;
        } binary;
        struct {
            ast_node *callee;
            ast_list *args;
        } call;
    };
};

void print_ast(ast_node *n);

ast_node *ast_simplify(ast_node *n, arena *a);
