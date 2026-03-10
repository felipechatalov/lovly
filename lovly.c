#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lexer/lexer.h"
#include "parser/parser.h"

bool INTERACTIVE_MODE = false;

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
    char *c = content;
    memset(c, 0, sizeof(content));

    Lexer lexer = lexer_new_itpr("stdin");

    while (1) {
      printf("ly >");

      memset(c, 0, sizeof(content));
      c = fgets(content, sizeof(content), stdin);
      size_t length = strlen(content);
      // remove '\n' at the end
      if (length > 0 && content[length - 1] == '\n') {
        content[length - 1] = '\0';
      }
      length--;

      if (c == NULL || !strcmp(c, "quit()")) {
        break;
      }
      // printf("[DEBUG]: got >'%s'\n", c);
      lexer_add_content(&lexer, c);

      Token *tokens = lexer_to_array(&lexer);

      int i = 0;
      Token t = tokens[i];
      while (t.kind != TOKEN_EOF) {
        t = tokens[++i];
      }

      Parser parser = parser_new(tokens, ++i);
      AstNode *node = parse_statement(&parser);
      // print_ast(node);
      execute_statement(node);

      printf("\n");
    }

    if (c == NULL) {
      printf("[ERROR] Error while reading from input.\n");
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
  Token t = lexer_next_token(&lexer);

  while (t.kind != TOKEN_EOF) {
    printf("%.*s %s [%lu,%lu] len: %lu\n", (int)t.text_len, t.text,
           token_kind_to_name(t.kind), t.line, t.col, t.text_len);

    t = lexer_next_token(&lexer);
  }

  free(content);
  return EXIT_SUCCESS;
}
