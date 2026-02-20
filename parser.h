#pragma once

#include "arena.h"
#include "ast.h"
#include "token.h"

typedef struct {
    arena *arena;
    tokenizer *tokenizer;
    u32 cur_token;
    ast_node *base_node;
} parser;

b8 parser_create(parser *p, arena *a);
b8 parser_parse(parser *p, tokenizer *t);
