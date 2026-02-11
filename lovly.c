#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lexer/lexer.h"
#include "parser/parser.h"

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

bool value_matches_data_type(Token *value, Token *type) {
  return (value->kind == TOKEN_NUMBER && type->kind == TOKEN_INT_TYPE) ||
         (value->kind == TOKEN_FLOAT && type->kind == TOKEN_FLOAT_TYPE) ||
         (value->kind == TOKEN_STRING && type->kind == TOKEN_STRING_TYPE) ||
         (type->kind == TOKEN_VOID_TYPE);
}

bool is_data_type(Token *tkn) {
  return tkn->kind == TOKEN_INT_TYPE || tkn->kind == TOKEN_FLOAT_TYPE ||
         tkn->kind == TOKEN_STRING_TYPE || tkn->kind == TOKEN_VOID_TYPE;
}

bool handle_float_declaration(Token *symbol, Token *value) {
  printf("handle_float_declaration(Token* %.*s, Token* %.*s)",
         (int)symbol->text_len, symbol->text, (int)value->text_len,
         value->text);
  return true;
}
bool handle_string_declaration(Token *symbol, Token *value) {
  printf("handle_string_declaration(Token* %.*s, Token* %.*s)",
         (int)symbol->text_len, symbol->text, (int)value->text_len,
         value->text);
  return true;
}
bool handle_void_declaration(Token *symbol, Token *value) {
  printf("handle_void_declaration(Token* %.*s, Token* %.*s)",
         (int)symbol->text_len, symbol->text, (int)value->text_len,
         value->text);
  return true;
}
bool handle_int_declaration(Token *symbol, Token *value) {
  printf("handle_int_declaration(Token* %.*s, Token* %.*s)",
         (int)symbol->text_len, symbol->text, (int)value->text_len,
         value->text);
  return true;
}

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
      // Token statement_token_stack[1024];
      while (tkn.kind != TOKEN_EOF) {
        // printf("%s, ", token_kind_to_name(tkn.kind));
        if (is_data_type(&tkn)) {
          Token type = tkn;

          tkn = lexer_next_token(&lexer);
          if (tkn.kind == TOKEN_SYMBOL) {
            Token symbol = tkn;

            tkn = lexer_next_token(&lexer);
            if (tkn.kind == TOKEN_EQUALS) {

              Token value = lexer_next_token(&lexer);
              if (!value_matches_data_type(&value, &type)) {
                printf("Value '%.*s' does not match '%.*s' type\n",
                       (int)value.text_len, value.text, (int)type.text_len,
                       type.text);
                goto _skip_parse;
              }
              if (lexer_next_token(&lexer).kind != TOKEN_SEMI_COLON) {
                printf("Expected ';' after '%.*s' value\n", (int)value.text_len,
                       value.text);
                goto _skip_parse;
              }

              printf("parsed: Declaration -> %.*s %.*s = %.*s\n",
                     (int)type.text_len, type.text, (int)symbol.text_len,
                     symbol.text, (int)value.text_len, value.text);
              switch (type.kind) {
              case TOKEN_INT_TYPE:
                handle_int_declaration(&symbol, &value);
                break;
              case TOKEN_FLOAT_TYPE:
                handle_float_declaration(&symbol, &value);
                break;
              case TOKEN_STRING_TYPE:
                handle_string_declaration(&symbol, &value);
                break;
              case TOKEN_VOID_TYPE:
                handle_void_declaration(&symbol, &value);
                break;
              default:
                break;
              }
            }
          }
        }

      _skip_parse:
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
    printf("%.*s %s [%lu,%lu] len: %lu\n", (int)t.text_len, t.text,
           token_kind_to_name(t.kind), t.line, t.col, t.text_len);

    t = lexer_next_token(&lexer);
  }

  free(content);
  return EXIT_SUCCESS;
}
