#include <stdio.h>

#include "lexer.h"

int joylang_runtime(char *program) {
  printf("PASSED PROGRAM: %s", program);

  TokenArray *tokens = joylang_lexer(program);

  if (tokens == NULL) {
    printf("Failed to get tokens.");
    return 1;
  }

  return 0;
}
