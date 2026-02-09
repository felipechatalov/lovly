#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lexer/lexer.h"

bool INTERACTIVE_MODE = false;

// size_t get_content_length(char *p, size_t max) {
//   size_t i = 0;
//   while (*p != '\0') {
//     if (i < max) {
//       return max;
//     }
//     p++;
//     i++;
//   }
//   return i;
// }

int main(int argc, char *argv[]) {
  char *file_path = NULL;
  // printf("argc -> %d\n", argc);
  if (argc > 1) {
    // assume argcv[1] is a path to a file
    // else, use default TEST_FILE
    file_path = argv[1];

    // for flags, check argv[2]..[n]
    for (size_t i = 2; i < argc; i++) {
      // Inverting the result because strcmp return 0 when strings are equal
      // for flags, check argv[2]..[n]
      if (!strcmp(argv[i], "-d")) {
        DEBUG_MODE = true;
      }

      if (!strcmp(argv[i], "-i")) {
        INTERACTIVE_MODE = true;
      }
    }
  }

  if (file_path == NULL) {
    // enter interactive mode
    char content[32];
    char *p = content;
    memset(p, 0, sizeof(content));

    // printf("chars ");
    // for (int i = 0; i < 32; i++) {
    //   printf("%d, ", content[i]);
    // }
    // printf("\n");

    while (1) {
      printf("ly >");
      memset(p, 0, sizeof(content));
      p = fgets(content, sizeof(content), stdin);
      size_t length = strlen(content);
      if (length > 0 && content[length - 1] == '\n') {
        content[length - 1] = '\0';
      }
      length--;

      if (p == NULL || !strcmp(p, "quit()")) {
        break;
      }
      printf("got >'%s'\n", p);

      Lexer lexer = lexer_new("stdin", p, length);
      Token tkn = lexer_next_token(&lexer);
      Token statement_token_stack[1024];
      while (tkn.kind != TOKEN_EOF) {
        printf("%s, ", token_kind_to_name(tkn.kind));

        tkn = lexer_next_token(&lexer);
      }
      printf("\n");
    }

    if (p == NULL) {
      printf("Error while reading from input.\n");
      return EXIT_FAILURE;
    }
    printf("Quitting lovly.\n");
    return EXIT_SUCCESS;
  }

  // interpret file passed as param
  FILE *file;
  file = fopen(file_path, "r");
  if (file == NULL) {
    printf("File '%s' not found\n", file_path);
    return EXIT_FAILURE;
  }
  char *content;
  content = read_file(file);
  fclose(file);

  Lexer lexer = lexer_new(file_path, content, strlen(content));

  Token t;

  t = lexer_next_token(&lexer);

  while (t.kind != TOKEN_EOF) {
    // printf("%.*s %s [%lu,%lu] len: %lu\n", (int)t.text_len, t.text,
    //        token_kind_to_name(t.kind), t.line, t.col, t.text_len);

    t = lexer_next_token(&lexer);
  }

  free(content);
  return EXIT_SUCCESS;
}
