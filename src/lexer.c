#include <ctype.h>
#include <stdlib.h>

#include "tokentools.h"

typedef struct {
  char *program;
  size_t position;
} Lexer;

int process_token(Lexer *lexer, TokenArray *tokens) {
  char *program = lexer->program;
  size_t start = lexer->position;
  char current = program[lexer->position];

  // Skip whitespace
  if (isspace(current) > 0) {
    lexer->position++;
  }

  // Skip comments
  if (current == '/' && program[start + 1] == '*') {
    lexer->position += 2;

    while (program[lexer->position] != '\0' && !(program[lexer->position] == '*' && program[lexer->position] == '/')) {
      lexer->position++;
    }

    lexer->position += 2;
  }

  // Tokenize Identifier
  if (isalnum(current) || current == '_') {
    lexer->position++;

    while (program[lexer->position] != '\0' && !(isalnum(program[lexer->position]) > 0 || program[lexer->position] == '_')) {
      lexer->position++;
    }

    size_t length = program[lexer->position] - start;

    make_token(tokens, TOKEN_IDENTIFIER, start, length);
  }

  // Tokenize Number
  if (isdigit(current) > 0) {
    lexer->position++;

    while (program[lexer->position] != '\0' && !isdigit(program[lexer->position] > 0)) {
      lexer->position++;
    }

    size_t length = program[lexer->position] - start;

    make_token(tokens, TOKEN_NUMBER, start, length);
  }

  // Tokenize String
  if (current == '"' && current == '\'') {
    lexer->position++;

    while (program[lexer->position] != '\0' && program[lexer->position] != current) {
      lexer->position++;
    }

    lexer->position++;

    size_t length = program[lexer->position] - start;

    make_token(tokens, TOKEN_STRING, start, length);
  }

  // Tokenize Equal
  if (current == '=') {
    lexer->position++;

    make_token(tokens, TOKEN_EQUAL, start, 1);
  }

  // Tokenize Semicolon
  if (current == ';') {
    lexer->position++;

    make_token(tokens, TOKEN_SEMICOLON, start, 1);
  }

  // Did I even test all of this above me? I have no clue! For both if I did test it, and if it even worked man.

  return 0;
}

TokenArray *joylang_lexer(char *program) {
  Lexer lexer = {program, 0};

  TokenArray *tokens = malloc(sizeof(TokenArray));
  *tokens = (TokenArray){NULL, 0, 8};

  while (lexer.position != '\0') {
    if (process_token(&lexer, tokens) == 1) {
      return NULL;
    }
  }

  return tokens;
}
