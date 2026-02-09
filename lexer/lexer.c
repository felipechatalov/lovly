#include "lexer.h"

#define FLAG_DEBUG_LEXER
#ifdef FLAG_DEBUG_LEXER
bool DEBUG_MODE = false;
#define LEXER_DEBUG(...)                                                       \
  do {                                                                         \
    if (DEBUG_MODE) {                                                          \
      fprintf(stderr, "[LEXER] ");                                             \
      fprintf(stderr, __VA_ARGS__);                                            \
    }                                                                          \
  } while (0)
#else
#define LEXER_DEBUG(...)
#endif

FILE *file;
// Literal tokens
// For now, its vital that longer tokens should be place earlier in the array
// for example: ++ should appear before + and -= should appear before -
Literal_token literal_tokens[] = {
    // 2-char tokens
    {.text = "--", .kind = TOKEN_DECREMENT},
    {.text = "-=", .kind = TOKEN_MINUS_EQUAL},
    {.text = "++", .kind = TOKEN_INCREMENT},
    {.text = "+=", .kind = TOKEN_PLUS_EQUAL},
    {.text = "<=", .kind = TOKEN_LESS_EQUALS_THAN},
    {.text = ">=", .kind = TOKEN_GREATER_EQUALS_THAN},
    {.text = "..", .kind = TOKEN_RANGE},

    // 1-char tokens
    {.text = "(", .kind = TOKEN_OPEN_PARENTHESIS},
    {.text = ")", .kind = TOKEN_CLOSE_PARENTHESIS},
    {.text = "[", .kind = TOKEN_OPEN_BRACKET},
    {.text = "]", .kind = TOKEN_CLOSE_BRACKET},
    {.text = "{", .kind = TOKEN_OPEN_CURLY},
    {.text = "}", .kind = TOKEN_CLOSE_CURLY},
    {.text = ";", .kind = TOKEN_SEMI_COLON},
    {.text = ",", .kind = TOKEN_COMMA},
    {.text = ":", .kind = TOKEN_COLON},
    {.text = ".", .kind = TOKEN_DOT},
    {.text = "-", .kind = TOKEN_MINUS},
    {.text = "/", .kind = TOKEN_SLASH},
    {.text = "*", .kind = TOKEN_STAR},
    {.text = "+", .kind = TOKEN_PLUS},
    {.text = "#", .kind = TOKEN_HASH},
    {.text = "<", .kind = TOKEN_LESS_THAN},
    {.text = ">", .kind = TOKEN_GREATER_THAN},
    {.text = "=", .kind = TOKEN_EQUALS},
    // {.text = "//", .kind = TOKEN_COMMENT}, // commented (ironically) because
    // we check for comments using 'lexer_skip_comment()'
};
#define literal_tokens_len (sizeof(literal_tokens) / sizeof(literal_tokens[0]))
Keyword_token keywords[] = {
    {.text = "for", .kind = TOKEN_FOR},
    {.text = "while", .kind = TOKEN_WHILE},
    {.text = "if", .kind = TOKEN_IF},
    {.text = "else", .kind = TOKEN_ELSE},
    {.text = "return", .kind = TOKEN_RETURN},
    {.text = "and", .kind = TOKEN_AND},
    {.text = "not", .kind = TOKEN_NOT},
    {.text = "or", .kind = TOKEN_OR},
    {.text = "class", .kind = TOKEN_CLASS},
    {.text = "float", .kind = TOKEN_FLOAT_TYPE},
    {.text = "string", .kind = TOKEN_STRING_TYPE},
    {.text = "void", .kind = TOKEN_VOID_TYPE},
    {.text = "const", .kind = TOKEN_CONST},
    {.text = "int", .kind = TOKEN_INT_TYPE},
};
#define keywords_len (sizeof(keywords) / sizeof(keywords[0]))

Lexer lexer_new(const char *filename, const char *content, size_t content_len) {
  Lexer lexer = {0};
  lexer.filename = filename;
  lexer.content = content;
  lexer.content_len = content_len;
  lexer.line = 1;
  lexer.bol = 0;
  lexer.cursor = 0;
  return lexer;
}

bool lexer_at_end(Lexer *lexer) { return lexer->cursor >= lexer->content_len; }

char lexer_peek(Lexer *lexer) {
  if (lexer_at_end(lexer))
    return '\0';
  return lexer->content[lexer->cursor];
}

char lexer_chop_char(Lexer *lexer) {
  if (lexer_at_end(lexer))
    return '\0';

  char ch = lexer_peek(lexer);

  lexer->cursor += 1;

  if (ch == '\n') {
    lexer->line += 1;
    lexer->bol = lexer->cursor;
  }

  LEXER_DEBUG("cursor->%lu, line->%lu, bol->%lu\n", lexer->cursor, lexer->line,
              lexer->bol);
  return ch;
}

bool lexer_starts_with(Lexer *lexer, const char *prefix) {
  size_t prefix_len = strlen(prefix);
  if (prefix_len == 0) {
    return true;
  }
  if (lexer->cursor + prefix_len - 1 >= lexer->content_len) {
    return false;
  }
  for (size_t i = 0; i < prefix_len; i++) {
    if (prefix[i] != lexer->content[lexer->cursor + i]) {
      return false;
    }
  }
  return true;
}

bool lexer_trim_left(Lexer *lexer) {
  if (!(lexer->cursor < lexer->content_len && isspace(lexer_peek(lexer)))) {
    return false;
  }

  while (lexer->cursor < lexer->content_len && isspace(lexer_peek(lexer))) {
    char ch = lexer_chop_char(lexer);
    if (ch == 10) {
      LEXER_DEBUG("Chopped char -> '\\n'");
    } else {
      LEXER_DEBUG("Chopped char -> '%c'", ch);
    }
    LEXER_DEBUG("cursor->%lu, line->%lu, bol->%lu\n", lexer->cursor,
                lexer->line, lexer->bol);
  }
  return true;
}

bool lexer_skip_comment(Lexer *lexer) {
  if (lexer_starts_with(lexer, "//")) {
    // new
    // skip 2 from '//' detected
    // skip until '\n' or EOF
    lexer->cursor += 2;
    while (lexer->cursor < lexer->content_len && lexer_peek(lexer) != '\n') {
      lexer->cursor++;
    }

    // old
    // skip rest of the line
    // int cur_line = lexer->line;
    // while (lexer->cursor < lexer->content_len && lexer->line == cur_line) {
    //   // lexer->cursor += 1;
    //   lexer_chop_char(lexer);
    // }

    return true;
  }
  return false;
}

bool is_symbol_start(char ch) { return isalpha(ch) || ch == '_'; }

bool is_symbol(char ch) { return isalnum(ch) || ch == '_'; }

Token lexer_next_token(Lexer *lexer) {
  while (lexer_trim_left(lexer) || lexer_skip_comment(lexer)) {
  }

  Token token = {
      .text = &lexer->content[lexer->cursor],
      .line = lexer->line,
      .col = lexer->cursor - lexer->bol + 1,
  };

  // TODO: check if '|| lexer->content[lexer->cursor] == '\0'' is a valid way of
  // returning EOF when null character is found
  if (lexer_at_end(lexer) || lexer->content[lexer->cursor] == '\0') {
    token.kind = TOKEN_EOF;
    return token;
  }

  // Iterate over all literal tokens
  for (size_t i = 0; i < literal_tokens_len; i++) {
    if (lexer_starts_with(lexer, literal_tokens[i].text)) {
      size_t text_len = strlen(literal_tokens[i].text);
      token.kind = literal_tokens[i].kind;
      token.text_len = text_len;
      lexer->cursor += text_len;

      return token;
    }
  }
  // And keywords
  // FIX: If any symbol starts with a keywork it is falsely classified as it
  // example: 'internal' would be a 'int_type' token
  for (size_t i = 0; i < keywords_len; i++) {
    if (lexer_starts_with(lexer, keywords[i].text)) {
      size_t text_len = strlen(keywords[i].text);
      token.kind = keywords[i].kind;
      token.text_len = text_len;
      lexer->cursor += text_len;

      return token;
    }
  }

  // Symbols
  if (is_symbol_start(lexer_peek(lexer))) {
    token.kind = TOKEN_SYMBOL;
    while (lexer->cursor < lexer->content_len &&
           is_symbol((lexer_peek(lexer)))) {
      lexer->cursor += 1;
      token.text_len += 1;
    }

    // TODO: make keyword detection like this would be better
    // if (is_keyword(get_n_chars(token.text, token.text_len))) {
    //   token.kind = keywords[i].kind;
    // }
    return token;
  }

  // Strings
  if (lexer_peek(lexer) == '"' || lexer_peek(lexer) == '\'') {
    token.kind = TOKEN_STRING;
    char quote = lexer_chop_char(lexer);
    token.text = &lexer->content[lexer->cursor];
    // token.col++;

    while (!lexer_at_end(lexer)) {
      char ch = lexer_peek(lexer);

      // handle escaped chars
      // if (ch == '\\') {
      //   lexer->cursor++;
      //   if (!lexer_at_end(lexer)) {
      //     lexer->cursor++;
      //   }
      //   continue;
      // }

      if (ch == quote) {
        lexer->cursor++;
        break;
      }

      if (ch == '\n') {
        printf("Multi-line comment not supported yet\n");
      }

      lexer->cursor += 1;
      token.text_len += 1;
      // if (lexer->content[lexer->cursor] == '"' ||
      //     lexer->content[lexer->cursor] == '\'') {
      //   lexer->cursor += 1;
      //   token.text_len += 1;
      //   break;
      // }
    }
    return token;
  }

  // Numbers
  if (isdigit(lexer_peek(lexer))) {
    token.kind = TOKEN_NUMBER;

    while (!lexer_at_end(lexer) && isdigit(lexer_peek(lexer))) {
      lexer->cursor++;
      token.text_len++;
    }
    // New
    if (!lexer_at_end(lexer) && lexer_peek(lexer) == '.' &&
        lexer->cursor + 1 < lexer->content_len &&
        isdigit(lexer->content[lexer->cursor + 1])) {

      token.kind = TOKEN_FLOAT;
      lexer->cursor++;
      token.text_len++;

      while (!lexer_at_end(lexer) && isdigit(lexer_peek(lexer))) {
        lexer->cursor++;
        token.text_len++;
      }

      // Old
      // Edge case with we see a dd-range operator while looking for a int/float
      // if (lexer_starts_with(lexer, "..")) {
      //   return token;
      // }

      // If we see one dot, it means we are talking about a float value
      // if (lexer_peek(lexer) == '.') {
      //   token.kind = TOKEN_FLOAT;
      //   lexer->cursor += 1;
      //   token.text_len += 1;
      //
      //   while (lexer->cursor < lexer->content_len &&
      //          isdigit(lexer_peek(lexer))) {
      //     lexer->cursor += 1;
      //     token.text_len += 1;
      //   }
      // }
    }
    return token;
  }

  lexer->cursor += 1;
  token.kind = TOKEN_INVALID;
  token.text_len = 1;
  fprintf(stderr, "[ERROR] %s:%lu:%lu: Invalid token '%.*s'\n", lexer->filename,
          token.line, token.col, (int)token.text_len, token.text);
  return token;
}

const char *token_kind_to_name(Token_kind kind) {
  switch (kind) {
  case TOKEN_EOF:
    return "<END>";
  case TOKEN_INVALID:
    return "<INVALID>";
  case TOKEN_HASH:
    return "<HASH>";
  case TOKEN_SYMBOL:
    return "<SYMBOL>";
  case TOKEN_OPEN_PARENTHESIS:
    return "<OPEN_PARENTHESIS>";
  case TOKEN_CLOSE_PARENTHESIS:
    return "<CLOSE_PARENTHESIS>";
  case TOKEN_OPEN_BRACKET:
    return "<OPEN_BRACKET>";
  case TOKEN_CLOSE_BRACKET:
    return "<CLOSE_BRACKET>";
  case TOKEN_OPEN_CURLY:
    return "<OPEN_CURLY>";
  case TOKEN_CLOSE_CURLY:
    return "<CLOSE_CURLY>";
  case TOKEN_SEMI_COLON:
    return "<SEMI_COLON>";
  case TOKEN_COLON:
    return "<COLON>";
  case TOKEN_DOT:
    return "<DOT>";
  case TOKEN_MINUS:
    return "<MINUS>";
  case TOKEN_SLASH:
    return "<SLASH>";
  case TOKEN_STAR:
    return "<STAR>";
  case TOKEN_EQUALS:
    return "<EQUALS>";
  case TOKEN_GREATER_THAN:
    return "<GREATER_THAN";
  case TOKEN_GREATER_EQUALS_THAN:
    return "<GREATER_EQUALS_THAN";
  case TOKEN_LESS_THAN:
    return "<LESS_THAN>";
  case TOKEN_LESS_EQUALS_THAN:
    return "<LESS_EQUALS_THAN>";
  case TOKEN_PLUS:
    return "<PLUS>";
  case TOKEN_STRING:
    return "<STRING>";
  case TOKEN_NUMBER:
    return "<NUMBER>";
  case TOKEN_FLOAT:
    return "<FLOAT>";
  case TOKEN_INCREMENT:
    return "<INCREMENT>";
  case TOKEN_PLUS_EQUAL:
    return "<PLUS_EQUAL>";
  case TOKEN_DECREMENT:
    return "<DECREMENT>";
  case TOKEN_MINUS_EQUAL:
    return "<MINUS_EQUAL>";
  case TOKEN_FOR:
    return "<FOR>";
  case TOKEN_WHILE:
    return "<WHILE>";
  case TOKEN_IF:
    return "<IF>";
  case TOKEN_ELSE:
    return "<ELSE>";
  case TOKEN_RETURN:
    return "<RETURN>";
  case TOKEN_AND:
    return "<AND>";
  case TOKEN_NOT:
    return "<NOT>";
  case TOKEN_OR:
    return "<OR>";
  case TOKEN_CLASS:
    return "<CLASS>";
  case TOKEN_COMMENT:
    return "<COMMENT>";
  case TOKEN_RANGE:
    return "<RANGE>";
  case TOKEN_COMMA:
    return "<COMMA>";
  case TOKEN_FLOAT_TYPE:
    return "<FLOAT_TYPE>";
  case TOKEN_STRING_TYPE:
    return "<STRING_TYPE>";
  case TOKEN_INT_TYPE:
    return "<INT_TYPE>";
  case TOKEN_VOID_TYPE:
    return "<VOID_TYPE>";
  case TOKEN_CONST:
    return "<CONST>";
  default:
    return "<NOT_FOUND>";
  }
  return NULL;
}

char *read_file(FILE *file) {
  fseek(file, 0, SEEK_END);
  long file_size = ftell(file);
  fseek(file, 0, SEEK_SET);

  char *buffer = (char *)malloc(file_size + 1);
  if (buffer == NULL) {
    printf("malloc failed\n");
    return NULL;
  }

  if (fread(buffer, 1, file_size, file) != file_size) {
    printf("File could not be read");
    fclose(file);
    free(buffer);
    return NULL;
  }

  buffer[file_size] = '\0';
  return buffer;
}

// int main(int argc, char *argv[]) {
//   char *file_path = TEST_FILE;
//   printf("argc -> %d\n", argc);
//   if (argc > 1) {
//     // assume argcv[1] is a path to a file
//     // else, use default TEST_FILE
//     file_path = argv[1];
//
//     // for flags, check argv[2]..[n]
//     for (size_t i = 2; i < argc; i++) {
//       // Inverting the result because strcmp return 0 when strings are equal
//       // for flags, check argv[2]..[n]
//       if (!strcmp(argv[i], "-d")) {
//         DEBUG_MODE = true;
//       }
//     }
//   }
//
//   file = fopen(file_path, "r");
//   if (file == NULL) {
//     printf("File '%s' not found\n", file_path);
//     return EXIT_FAILURE;
//   }
//
//   char *content;
//   content = read_file(file);
//
//   fclose(file);
//   // const char *content = "#include \"stdio.h\"\n"
//   //                       "\n"
//   //                       "int main(int argc, char* argv[]){"
//   //                       "  print(\"Hello World\");"
//   //                       "  string variable = \"c\";"
//   //                       "  float sec2 = 2.3;"
//   //                       "  int mil = 1000000;"
//   //                       "  return 0;"
//   //                       "}";
//
//   Lexer lexer = lexer_new(file_path, content, strlen(content));
//
//   Token t;
//   size_t tokens_index = 0;
//   Token tokens[1024];
//
//   t = lexer_next_token(&lexer);
//
//   while (t.kind != TOKEN_EOF) {
//     // fprintf(stderr, "%.*s %s\n", t.text_len, t.text,
//     //         token_kind_to_name(t.kind));
//     printf("%.*s %s [%lu,%lu] len: %lu\n", (int)t.text_len, t.text,
//            token_kind_to_name(t.kind), t.line, t.col, t.text_len);
//
//     tokens[tokens_index] = t;
//     tokens_index++;
//     t = lexer_next_token(&lexer);
//   }
//
//   printf("token_length=%lu\n", tokens_index);
//
//   free(content);
//   return EXIT_SUCCESS;
// }
