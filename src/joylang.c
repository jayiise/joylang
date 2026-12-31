#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "runtime.h"

char *JOYLANG_ROOT;
char JOYLANG_DATA[64];
char JOYLANG_PAGES[64];
char JOYLANG_VERSION[16];
char *PWD;

int get_joylang_data() {
  JOYLANG_ROOT = getenv("JOYLANG_ROOT");

  if (JOYLANG_ROOT == NULL) {
    printf("Failed to get environment variable 'JOYLANG_ROOT'.\n");
    return 1;
  }

  PWD = getenv("PWD");

  if (PWD == NULL) {
    printf("Failed to get environment variable 'PWD'. You're cooked.\n");
  }

  snprintf(JOYLANG_DATA, sizeof(JOYLANG_DATA), "%s/usr/share/joylang", JOYLANG_ROOT);
  snprintf(JOYLANG_PAGES, sizeof(JOYLANG_PAGES), "%s/pages", JOYLANG_DATA);

  char version_path[64];

  snprintf(version_path, sizeof(version_path), "%s/VERSION", JOYLANG_DATA);

  FILE *version_file = fopen(version_path, "r");

  if (version_file == NULL) {
    printf("Failed to get version file.\n");
    return 1;
  }

  if (fgets(JOYLANG_VERSION, sizeof(JOYLANG_VERSION), version_file) == NULL) {
    printf("Failed to read version file.\n");
    return 1;
  }

  JOYLANG_VERSION[strcspn(JOYLANG_VERSION, "\n")] = '\0';

  fclose(version_file);
  return 0;
}

int print_page(char *page_path) {
  char full_page_path[64];

  snprintf(full_page_path, sizeof(full_page_path), "%s/%s", JOYLANG_PAGES, page_path);

  FILE *page_file = fopen(full_page_path, "r");

  if (page_path == NULL) {
    printf("Failed to get page file.\n");
    return 1;
  }

  char buffer[256];

  while (fgets(buffer, sizeof(buffer), page_file) != NULL) {
    printf("%s", buffer);
  }

  fclose(page_file);
  return 0;
}

int run_program(char program_path[]) {
  char full_program_path[128];

  snprintf(full_program_path, sizeof(full_program_path), "%s/%s", PWD, full_program_path);

  FILE *program_file = fopen(full_program_path, "r");

  if (program_file == NULL) {
    printf("Failed to get program file.\n");
    return 1;
  }

  fseek(program_file, 0, SEEK_END);
  size_t size = ftell(program_file);
  rewind(program_file);

  char *source = malloc(size + 1);

  fread(source, 1, size, program_file);
  source[size] = '\0';

  joylang_runtime(source);

  fclose(program_file);

  return 0;
}

int main(int argc, char *argv[]) {
  if (get_joylang_data() > 0) {
    return 1;
  }

  if (argc < 2) {
    printf("No commands specified. Use the 'help' command for some help.\n");
    return 1;
  }

  if (strcmp(argv[1], "help") == 0 || strcmp(argv[1], "h") == 0) {
    return print_page("help");
  } else if (strcmp(argv[1], "version") == 0 || strcmp(argv[1], "v") == 0) {
    printf("%s\n", JOYLANG_VERSION);
    return 0;
  } else if (strcmp(argv[1], "run") == 0 || strcmp(argv[1], "r") == 0) {
    return run_program(argv[2]);
  } else if (strcmp(argv[1], "info-ydws") == 0) {
    printf("JOYLANG_VERSION = %s\nJOYLANG_ROOT = %s\nJOYLANG_DATA = %s\nJOYLANG_PAGES = %s\nPWD = %s\n", JOYLANG_VERSION, JOYLANG_ROOT, JOYLANG_DATA, JOYLANG_PAGES, PWD);
    return 0;
  } else {
    printf("Command '%s' does not exist.", argv[1]);
    return 1;
  }
}
