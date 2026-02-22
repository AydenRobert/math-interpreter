#include "parser.h"
#include "arena.h"
#include "ast.h"
#include "token.h"
#include "utils.h"

#define TOK_EOF ((token){.type = TOKEN_NONE})
#define TOKEN_EOF TOKEN_NONE

#define AST_ALLOC(p) arena_alloc(p->arena, sizeof(ast_node))
#define LIST_ALLOC(p) arena_alloc(p->arena, sizeof(ast_list))

token tok_peek(parser *p);
token tok_consume(parser *p);
b8 tok_match(parser *p, token_type type);
token tok_expect(parser *p, token_type type);

b8 is_prefix(token_type t);
b8 is_infix(token_type t);
b8 is_postfix(token_type t);

b8 starts_atom(token_type t);

binary_op tok_to_binary_op(token_type t);
u32 get_prec(binary_op op);
b8 right_assoc(binary_op op);

ast_node *parse_expr(parser *p);
ast_node *parse_atom(parser *p);
ast_node *parse_primary(parser *p);
ast_node *parse_prefix(parser *p);
ast_node *parse_binops(parser *p, ast_node *lhs, u32 prec);
ast_node *parse_postfix(parser *p, ast_node *primary);
ast_list *parse_args(parser *p);
ast_node *parse_num(parser *p);
ast_node *parse_ident(parser *p);

b8 parser_create(parser *p, arena *a) {
    if (!p || !a) {
        return false;
    }
    p->arena = a;
    p->cur_token = 0;
    return true;
}

b8 parser_parse(parser *p, tokenizer *t) {
    if (!p || !t) {
        return false;
    }
    p->tokenizer = t;
    p->base_node = parse_expr(p);

    return true;
}

token tok_peek(parser *p) {
    if (p->cur_token >= p->tokenizer->tokens.size) {
        return TOK_EOF;
    }
    return ((token *)(p->tokenizer->tokens.elements))[p->cur_token];
}

token tok_consume(parser *p) {
    token t = tok_peek(p);
    if (t.type != TOKEN_EOF) {
        p->cur_token++;
    }
    return t;
}

b8 tok_match(parser *p, token_type type) {
    if (tok_peek(p).type == type) {
        tok_consume(p);
        return true;
    }
    return false;
}

token tok_expect(parser *p, token_type type) {
    if (tok_peek(p).type != type) {
        return TOK_EOF;
    }
    return tok_consume(p);
}

b8 is_prefix(token_type t) { return t == TOKEN_PLUS || t == TOKEN_MINUS; }

b8 is_infix(token_type t) {
    return t == TOKEN_PLUS || t == TOKEN_MINUS || t == TOKEN_STAR ||
           t == TOKEN_SLASH || t == TOKEN_CARROT || t == TOKEN_EQUALS;
}

b8 is_postfix(token_type t) { return t == TOKEN_BANG || t == TOKEN_LPAREN; }

b8 starts_atom(token_type t) {
    return t == TOKEN_LPAREN || t == TOKEN_NUMERIC || t == TOKEN_IDENTIFIER;
}

binary_op tok_to_binary_op(token_type t) {
    switch (t) {
    case TOKEN_PLUS:
        return BINARY_OP_ADD;
    case TOKEN_MINUS:
        return BINARY_OP_SUB;
    case TOKEN_STAR:
        return BINARY_OP_MUL;
    case TOKEN_SLASH:
        return BINARY_OP_DIV;
    case TOKEN_CARROT:
        return BINARY_OP_POW;
    case TOKEN_EQUALS:
        return BINARY_OP_EQUALS;
    default:
        return BINARY_OP_NONE;
    }
}

u32 get_prec(binary_op op) {
    switch (op) {
    case BINARY_OP_NONE:
    case BINARY_OP_EQUALS:
        return 0;
    case BINARY_OP_ADD:
    case BINARY_OP_SUB:
        return 10;
    case BINARY_OP_MUL:
    case BINARY_OP_DIV:
        return 20;
    case BINARY_OP_POW:
        return 30;
        break;
    }
}

b8 right_assoc(binary_op op) {
    switch (op) {
    case BINARY_OP_POW:
        return true;
    default:
        return false;
    }
}

ast_node *parse_expr(parser *p) {
    ast_node *n = 0;

    n = parse_atom(p);

    return parse_binops(p, n, 0);
}

ast_node *parse_atom(parser *p) {
    ast_node *n = 0;

    // expressions can start with a prefix
    if (is_prefix(tok_peek(p).type)) {
        n = parse_prefix(p);
    } else {
        n = parse_primary(p);
    }
    if (!n)
        return 0;

    while (is_postfix(tok_peek(p).type)) {
        n = parse_postfix(p, n);
        if (!n) {
            return 0;
        }
    }

    return n;
}

ast_node *parse_primary(parser *p) {
    token t = tok_peek(p);

    ast_node *n = 0;
    switch (t.type) {
    case TOKEN_NUMERIC:
        n = parse_num(p);
        break;
    case TOKEN_IDENTIFIER:
        n = parse_ident(p);
        break;
    case TOKEN_LPAREN:
        tok_consume(p);
        n = parse_expr(p);
        if (tok_expect(p, TOKEN_RPAREN).type == TOKEN_EOF) {
            return 0;
        }
        break;
    default:
        break;
    }

    return n;
}

ast_node *parse_prefix(parser *p) {
    token t = tok_peek(p);
    unary_op op = UNARY_OP_NONE;

    if (t.type == TOKEN_PLUS) {
        op = UNARY_OP_POS;
    } else if (t.type == TOKEN_MINUS) {
        op = UNARY_OP_NEG;
    }

    if (op == UNARY_OP_NONE) {
        return 0;
    }

    tok_consume(p);
    ast_node *n = AST_ALLOC(p);
    *n = (ast_node){0};
    n->type = AST_UNARY;
    n->unary.op = op;

    if (is_prefix(tok_peek(p).type)) {
        n->unary.primary = parse_prefix(p);
    } else {
        n->unary.primary = parse_primary(p);
    }

    return n;
}

ast_node *parse_binops(parser *p, ast_node *lhs, u32 min_prec) {
    // check to see if next operator is greater than current prec
    // if so, parse binops
    // if not, exit to outer layer...
    // 1 + 2 * 3 + 4 * 5

    for (;;) {
        token t = tok_peek(p);
        b8 implicit_mult = false;

        if (starts_atom(t.type)) {
            implicit_mult = true;
        } else if (!is_infix(t.type)) {
            break;
        }

        u32 prec = implicit_mult ? get_prec(BINARY_OP_MUL)
                                 : get_prec(tok_to_binary_op(t.type));
        if (prec < min_prec)
            break;

        binary_op op = implicit_mult ? BINARY_OP_MUL : tok_to_binary_op(t.type);
        if (op == BINARY_OP_NONE)
            break;

        if (!implicit_mult) {
            tok_consume(p);
        }

        ast_node *rhs = parse_atom(p);
        if (!rhs)
            return 0;

        for (;;) {
            token t2 = tok_peek(p);
            if (starts_atom(t2.type)) {
                implicit_mult = true;
            } else if (!is_infix(t2.type)) {
                break;
            }

            binary_op op2 =
                implicit_mult ? BINARY_OP_MUL : tok_to_binary_op(t2.type);
            u32 prec2 = get_prec(op2);

            u32 rhs_min_prec = right_assoc(op2) ? prec : prec + 1;

            if (prec2 < rhs_min_prec)
                break;

            rhs = parse_binops(p, rhs, rhs_min_prec);
            if (!rhs)
                return 0;
        }

        ast_node *n = AST_ALLOC(p);
        n->type = AST_BINARY;
        n->binary.op = op;
        n->binary.lhs = lhs;
        n->binary.rhs = rhs;
        lhs = n;
    }

    return lhs;
}

ast_node *parse_postfix(parser *p, ast_node *primary) {
    ast_node *n = 0;

    if (tok_match(p, TOKEN_BANG)) {
        n = AST_ALLOC(p);
        n->type = AST_UNARY;
        n->unary.op = UNARY_OP_FACT;
        n->unary.primary = primary;
    } else if (primary->type == AST_IDENT && tok_match(p, TOKEN_LPAREN)) {
        n = AST_ALLOC(p);
        n->type = AST_CALL;
        n->call.callee = primary;
        n->call.args = parse_args(p);
        if (tok_expect(p, TOKEN_RPAREN).type == TOKEN_EOF) {
            return 0;
        }
    }

    return n;
}

ast_list *parse_args(parser *p) {
    ast_node *node_arr[10];
    u32 node_idx = 0;

    node_arr[node_idx++] = parse_expr(p);

    while (tok_match(p, TOKEN_COMMA)) {
        node_arr[node_idx++] = parse_expr(p);
    }

    ast_list *l = LIST_ALLOC(p);
    l->nodes = arena_push(p->arena, sizeof(ast_node *) * node_idx, node_arr);
    l->len = node_idx;

    return l;
}

ast_node *parse_num(parser *p) {
    if (tok_peek(p).type != TOKEN_NUMERIC) {
        return 0;
    }
    token t = tok_consume(p);

    ast_node *n = AST_ALLOC(p);
    n->type = AST_NUM;
    n->num.val = atof_len(t.start, t.len);
    return n;
}

ast_node *parse_ident(parser *p) {
    if (tok_peek(p).type != TOKEN_IDENTIFIER) {
        return 0;
    }
    token t = tok_consume(p);

    ast_node *n = AST_ALLOC(p);
    n->type = AST_IDENT;
    n->ident.name.start = t.start;
    n->ident.name.len = t.len;
    return n;
}
