#include "token.h"
#include "arena.h"
#include "queue.h"
#include "reader.h"
#include "utils.h"
#include <stdio.h>

static char token_types[TOKEN_MAX - 1][11] = {
    "numeric\0", "identifier\0", "plus\0",   "minus\0",  "star\0",  "slash\0",
    "carrot\0",  "bang\0",       "lparen\0", "rparen\0", "comma\0", "equals\0",
};

b8 is_numeric(char c);
b8 is_identifier_start(char c);
b8 is_identifier_cont(char c);
b8 is_whitespace(char c);

b8 tokenize_numeric(tokenizer *t);
b8 tokenize_identifier(tokenizer *t);
b8 tokenize_symbol(tokenizer *t);

b8 tokenizer_create(tokenizer *t, u32 max_tokens, arena *a) {
    if (!t || !max_tokens || !a) {
        return false;
    }

    queue_create(&t->tokens, max_tokens, sizeof(token), a);
    t->arena = a;
    return true;
}

b8 tokenizer_tokenize(tokenizer *t, char *str) {
    reader_create(&t->reader, str);

    while (reader_peek(&t->reader)) {
        char c = reader_peek(&t->reader);
        if (is_whitespace(c)) {
            reader_consume(&t->reader);
        } else if (is_numeric(c)) {
            tokenize_numeric(t);
        } else if (is_identifier_start(c)) {
            tokenize_identifier(t);
        } else {
            tokenize_symbol(t);
        }
    }

    return true;
}

b8 is_numeric(char c) { return (c >= '0' && c <= '9') || c == '.'; }

b8 is_identifier_start(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

b8 is_identifier_cont(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9') || c == '_';
}

b8 is_whitespace(char c) { return c == '\t' || c == ' '; }

b8 tokenize_numeric(tokenizer *t) {
    token tok = {0};
    tok.type = TOKEN_NUMERIC;
    tok.start = reader_get_cur_ptr(&t->reader);

    for (char c = reader_peek(&t->reader); is_numeric(c);
         c = reader_peek(&t->reader)) {
        tok.len++;
        reader_consume(&t->reader);
    }

    queue_push(&t->tokens, &tok);

    return true;
}

b8 tokenize_identifier(tokenizer *t) {
    token tok = {0};
    tok.type = TOKEN_IDENTIFIER;
    tok.start = reader_get_cur_ptr(&t->reader);

    for (char c = reader_peek(&t->reader); is_identifier_cont(c);
         c = reader_peek(&t->reader)) {
        tok.len++;
        reader_consume(&t->reader);
    }

    queue_push(&t->tokens, &tok);

    return true;
}

b8 tokenize_symbol(tokenizer *t) {
    token tok = {0};
    tok.start = reader_get_cur_ptr(&t->reader);
    tok.len = 1;

    char c = reader_consume(&t->reader);
    switch (c) {
    case '+':
        tok.type = TOKEN_PLUS;
        break;
    case '-':
        tok.type = TOKEN_MINUS;
        break;
    case '*':
        tok.type = TOKEN_STAR;
        break;
    case '/':
        tok.type = TOKEN_SLASH;
        break;
    case '^':
        tok.type = TOKEN_CARROT;
        break;
    case '!':
        tok.type = TOKEN_BANG;
        break;
    case '(':
        tok.type = TOKEN_LPAREN;
        break;
    case ')':
        tok.type = TOKEN_RPAREN;
        break;
    case ',':
        tok.type = TOKEN_COMMA;
        break;
    case '=':
        tok.type = TOKEN_EQUALS;
        break;
    default:
        return false;
    }

    queue_push(&t->tokens, &tok);

    return true;
}

void stringify_token(char *buffer, u32 len, token *t) {
    snprintf(buffer, len, "TOKEN: {%s, %.*s}", token_types[t->type - 1],
             (i32)t->len, t->start);
}

void print_tokens(token *t, u32 len) {
    char buffer[100];
    for (u32 i = 0; i < len; i++) {
        stringify_token(buffer, 100, &t[i]);
        printf("%s\n", buffer);
    }
}
