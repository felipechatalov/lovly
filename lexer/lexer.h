#ifndef LEXER_H
#define LEXER_H

#include <assert.h>
#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern bool DEBUG_MODE;

typedef enum {
  TOKEN_EOF = 0,
  TOKEN_INVALID,
  TOKEN_HASH,
  TOKEN_SYMBOL,
  TOKEN_OPEN_PARENTHESIS,
  TOKEN_CLOSE_PARENTHESIS,
  TOKEN_OPEN_BRACKET,
  TOKEN_CLOSE_BRACKET,
  TOKEN_OPEN_CURLY,
  TOKEN_CLOSE_CURLY,
  TOKEN_SEMI_COLON,
  TOKEN_COLON,
  TOKEN_DOT,
  TOKEN_MINUS,
  TOKEN_DECREMENT,
  TOKEN_MINUS_EQUAL,
  TOKEN_SLASH,
  TOKEN_STAR,
  TOKEN_PLUS,
  TOKEN_INCREMENT,
  TOKEN_PLUS_EQUAL,
  TOKEN_LESS_THAN,
  TOKEN_GREATER_THAN,
  TOKEN_EQUALS,
  TOKEN_LESS_EQUALS_THAN,
  TOKEN_GREATER_EQUALS_THAN,
  TOKEN_STRING,
  TOKEN_NUMBER,
  TOKEN_FLOAT,
  TOKEN_FOR,
  TOKEN_WHILE,
  TOKEN_IF,
  TOKEN_ELSE,
  TOKEN_RETURN,
  TOKEN_AND,
  TOKEN_NOT,
  TOKEN_OR,
  TOKEN_CLASS,
  TOKEN_COMMENT,
  TOKEN_RANGE,
  TOKEN_COMMA,
  TOKEN_FLOAT_TYPE,
  TOKEN_STRING_TYPE,
  TOKEN_INT_TYPE,
  TOKEN_VOID_TYPE,
  TOKEN_CONST,
} Token_kind;

typedef struct {
  Token_kind kind;
  const char *text;
} Literal_token;

typedef struct {
  Token_kind kind;
  const char *text;
} Keyword_token;

typedef struct {
  Token_kind kind;
  const char *text;
  size_t col;
  size_t line;
  size_t text_len;
  size_t offset;
} Token;

typedef struct {
  const char *filename;
  const char *content;
  size_t content_len;
  size_t cursor;
  size_t line;
  size_t bol;
} Lexer;

bool lexer_at_end(Lexer *lexer);
char lexer_peek(Lexer *lexer);
Lexer lexer_new(const char *filename, const char *content, size_t content_len);
Lexer lexer_new_itpr(const char *filename);
bool lexer_add_content(Lexer *lexer, const char *content);
Token lexer_next_token(Lexer *lexer);
const char *token_kind_to_name(Token_kind token);
char *read_file(FILE *file);
Token *lexer_to_array(Lexer *lexer);
int token_to_string(char *buf, size_t buf_len, Token *token);

#endif // LEXER_H
