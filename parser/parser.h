#ifndef PARSER_H
#define PARSER_H

#include "../lexer/lexer.h"
#include <stdarg.h>

// #include <string.h>

#define MAX_VARS 128

typedef struct {
  Token *tokens;
  int current;
  int count;
} Parser;

typedef enum {
  READ_AS_INT,
  READ_AS_FLOAT,
  READ_AS_STRING,
  READ_AS_VOID, // prob hex or bin in future
} readAs;

typedef struct {
  readAs readAs;
  union {
    int _int;
    float _float;
    char *_string;
    int _x;
    const char *_var;
  };
} LiteralUnion;

typedef struct {
  readAs type;
  char *name;
  LiteralUnion value;
} SymlItem;

typedef enum {
  NODE_INT_LITERAL,
  NODE_FLOAT_LITERAL,
  NODE_STRING_LITERAL,
  NODE_VOID_LITERAL,
  NODE_VARIABLE,
  NODE_DECLARATION,
  NODE_ASSIGNMENT,
  NODE_TYPE_INT,
  NODE_TYPE_FLOAT,
  NODE_TYPE_STRING,
  NODE_TYPE_VOID,
} NodeKind;

int get_variable(char *name);
void set_variable(char *name, int value);

// maybe..
// {
//  TokenKind kind,
//  AstNode* left,
//  AstNode* right
//  struct {
//    assign ...
//    literal ...
//  }
//
// }
typedef struct AstNode {
  NodeKind kind;
  struct AstNode *left;
  struct AstNode *right;
  union {
    struct {
      const char *type_name;
    } type;

    // Assignment: a = 5;
    struct {
      const char *assignment_type;
    } assign;

    // Literals
    LiteralUnion literal;

    // Variable reference
    struct {
      const char *name;
    } variable;
  };
} AstNode;

LiteralUnion evaluate_expression(AstNode *expr);
void execute_statement(AstNode *stmt);
Token *current(Parser *p);
Token *consume(Parser *p);
Token *peek(Parser *p, int offset);
void advance(Parser *p);
int match(Parser *p, Token_kind type);
int equals_any(Token_kind type, size_t num, ...);
int expect(Parser *p, Token_kind type, const char *msg);
AstNode *parse_expression(Parser *p);
AstNode *parse_declaration(Parser *p);
AstNode *parse_assignment(Parser *p);
AstNode *parse_statement(Parser *p);
Parser parser_new(Token *arr, size_t size);
void print_ast(AstNode *node);
const char *node_kind_to_name(NodeKind kind);
NodeKind token_literal_to_node_literal(Token_kind kind);
NodeKind token_type_to_node_type(Token_kind kind);
void syml_set_variable(readAs type, AstNode *symbol, LiteralUnion value);
LiteralUnion syml_get_variable_value(const char *symbol);
readAs syml_get_variable_type(const char *symbol);
void printLiteralUnion(LiteralUnion lu, readAs ra);
void free_memory();
void safe_quit(char *reason);
#endif // PARSER_H
