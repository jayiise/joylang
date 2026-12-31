#ifndef JOYLANG_TOKENTOOLS_H
#define JOYLANG_TOKENTOOLS_H

#include <stddef.h>

typedef enum {
  TOKEN_IDENTIFIER,
  TOKEN_NUMBER,
  TOKEN_STRING,
  TOKEN_EQUAL,
  TOKEN_SEMICOLON
} TokenType;

typedef struct {
  TokenType token;
  size_t start;
  size_t length;
} Token;

typedef struct {
  Token *tokens;
  size_t amount;
  size_t capacity;
} TokenArray;

int add_token(TokenArray *array, Token token);

int make_token(TokenArray *array, TokenType type, size_t start, size_t length);

#endif
