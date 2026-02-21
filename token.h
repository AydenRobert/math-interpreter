#pragma once

#include "arena.h"
#include "defines.h"
#include "queue.h"
#include "reader.h"
#include "stack.h"

typedef enum {
    TOKEN_NONE = 0x00,
    TOKEN_NUMERIC,
    TOKEN_IDENTIFIER,
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_STAR,
    TOKEN_SLASH,
    TOKEN_CARROT,
    TOKEN_BANG,
    TOKEN_LPAREN,
    TOKEN_RPAREN,
    TOKEN_COMMA,
    TOKEN_EQUALS,
    TOKEN_MAX,
} token_type;

typedef struct {
    token_type type;
    char *start;
    u64 len;
} token;

typedef struct {
    reader reader;
    queue tokens;
    arena *arena;
} tokenizer;

b8 tokenizer_create(tokenizer *t, u32 max_tokens, arena *a);
b8 tokenizer_tokenize(tokenizer *t, char *str);

void stringify_token(char *buffer, u32 len, token *t);
void print_tokens(token *t, u32 len);
