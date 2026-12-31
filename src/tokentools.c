#include <stdint.h>
#include <stdlib.h>

#include "tokentools.h"

int add_token(TokenArray *array, Token token) {
  if (array->amount == array->capacity) {
    size_t new_capacity = array->capacity * 2;

    if (new_capacity < array->capacity ||
        new_capacity > SIZE_MAX / sizeof(*array->tokens)) {
      return 1;
    }

    Token *new_tokens = realloc(array->tokens, new_capacity * sizeof(*new_tokens));
    if (new_tokens == NULL) {
      return 1;
    }

    array->tokens = new_tokens;
    array->capacity = new_capacity;
  }

  array->tokens[array->amount] = token;
  array->amount++;

  return 0;
}

int make_token(TokenArray *array, TokenType type, size_t start, size_t length) {
  Token token = {type, start, length};

  return add_token(array, token);
}
