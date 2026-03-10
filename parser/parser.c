#include "parser.h"

#include <stdlib.h>
#include <string.h>

#define MAX_VARS 128

SymlItem symbol_table[MAX_VARS];
int var_count = 0;

readAs syml_get_variable_type(const char *symbol) {
  // printf("getsyml\n");
  for (int i = 0; i < var_count; i++) {
    if (strcmp(symbol_table[i].name, symbol) == 0) {
      // printf("sym d %d\n", symbol_table[i].value._int);
      return symbol_table[i].type;
    }
  }
  printf("[ERROR] Variable '%s' not defined\n", symbol);
  safe_quit("Variable not defined");
  return -1;
}

LiteralUnion syml_get_variable_value(const char *symbol) {
  // printf("getsyml\n");
  for (int i = 0; i < var_count; i++) {
    if (strcmp(symbol_table[i].name, symbol) == 0) {
      // printf("sym d %d\n", symbol_table[i].value._int);
      // ra = &symbol_table[i].type;
      return symbol_table[i].value;
    }
  }
  printf("[ERROR] Variable '%s' not defined\n", symbol);
  safe_quit("Variable not defined");
  return symbol_table[0].value;
}

// should receive type, symbol and value nodes
void syml_set_variable(readAs type, AstNode *symbol, LiteralUnion value) {
  // printf("setsyml\n");
  for (int i = 0; i < var_count; i++) {
    if (strcmp(symbol_table[i].name, symbol->variable.name) == 0) {
      symbol_table[i].value = value;
      return;
    }
  }

  // If full
  if (var_count >= MAX_VARS) {
    printf("[ERROR] Symbol table full\n");
    safe_quit("Symbol table full");
    return;
  }

  symbol_table[var_count].name = strdup(symbol->variable.name);
  symbol_table[var_count].value = value;
  if (type != -1) {
    symbol_table[var_count].type = type;
  }
  // printf("symbol_table[var_count].name=%s\n", symbol_table[var_count].name);
  // printf("symbol_table[var_count].value=%f\n",
  //        symbol_table[var_count].value._float);
  // printf("symbol_table[var_count].type=%d\n", symbol_table[var_count].type);
  var_count++;
  return;
}

LiteralUnion evaluate_expression(AstNode *expr) {
  LiteralUnion lu = {0};
  if (!expr) {
    return lu;
  }

  if (expr->kind == NODE_STRING_LITERAL) {
    return expr->literal;
  }

  return expr->literal;
}

readAs node_type_to_readas_type(NodeKind kind) {
  // printf("nttdt %s\n", node_kind_to_name(kind));
  switch (kind) {
  case NODE_TYPE_INT:
    return READ_AS_INT;
  case NODE_TYPE_FLOAT:
    return READ_AS_FLOAT;
  case NODE_TYPE_STRING:
    return READ_AS_STRING;
  case NODE_TYPE_VOID:
    return READ_AS_VOID;
  default:
    safe_quit("Not a valid type");
    return -1;
  }
}

void execute_statement(AstNode *stmt) {
  // printf("execstmt = %s\n", node_kind_to_name(stmt->kind));
  if (!stmt) {
    // printf("!stmt\n");
    return;
  }

  if (stmt->kind == NODE_DECLARATION) {
    // printf("node_decl\n");
    // declaration needs both left and right to be not-null
    if (!stmt->left) {
      // printf("left\n");
      return;
    }
    if (!stmt->right) {
      // printf("right\n");
      return;
    }
    if (stmt->right->kind == NODE_VARIABLE) {
      // printf("node_var\n");
      syml_set_variable(node_type_to_readas_type(stmt->left->kind), stmt->right,
                        (LiteralUnion){0});
      return;
    }

    if (stmt->right->kind == NODE_ASSIGNMENT) {
      if (stmt->right->left->kind == NODE_VARIABLE) {
        syml_set_variable(node_type_to_readas_type(stmt->left->kind),
                          stmt->right->left, stmt->right->right->literal);
        return;
      }
    }
    // printf("stmt->right->kind = %s\n", node_kind_to_name(stmt->right->kind));
    execute_statement(stmt->right);
    return;
  }

  if (stmt->kind == NODE_ASSIGNMENT) {
    // printf("node_assign\n");
    // assignment needs both left and right to be not-null
    if (!stmt->left) {
      // printf("left\n");
      return;
    }
    if (!stmt->right) {
      // printf("right\n");
      return;
    }
    syml_set_variable(-1, stmt->left, evaluate_expression(stmt->right));
    return;
  }

  if (stmt->kind == NODE_VARIABLE) {
    // printf("adjkaskdja\n");
    // printf("stmt->left->variable.name = %s\n", stmt->variable.name);
    LiteralUnion buf = syml_get_variable_value(stmt->variable.name);
    readAs ra = syml_get_variable_type(stmt->variable.name);
    printf("'%s' = ", stmt->variable.name);
    printLiteralUnion(buf, ra);
    return;
  }

  return;
}

void printLiteralUnion(LiteralUnion lu, readAs ra) {
  // printf("lu->%d\n", lu._int);
  // printf("ra->%d\n", ra);
  switch (ra) {
  case READ_AS_INT:
    printf("INT(%d)\n", lu._int);
    break;
  case READ_AS_FLOAT:
    printf("FLOAT(%f)\n", lu._float);
    break;
  case READ_AS_STRING:
    printf("STRING(%s)\n", lu._string);
    break;
  case READ_AS_VOID:
    printf("VOID(%d)\n", lu._x);
    break;
  }
  return;
}

/* Return: current token.
 * Note: dont consume returned token.
 */
Token *current(Parser *p) { return &p->tokens[p->current]; }

/* Return: current token.
 * Note: consume returned token.
 */
Token *consume(Parser *p) { return &p->tokens[p->current++]; }

/* Return: token 'current + offset' token.
 * Note: dont consume any tokens.
 */
Token *peek(Parser *p, int offset) {
  int idx = p->current + offset;
  if (idx >= p->count) {
    // Token eof = {TOKEN_EOF, NULL};
    Token *eof = malloc(sizeof(Token));
    eof->kind = EOF;
    return eof;
  }
  return &p->tokens[idx];
}

/* Note: increment current value by 1.
 *
 */
void advance(Parser *p) {
  if (p->current + 1 < p->count) {
    p->current++;
  }
}

/* Return: true if current matches type
 * Note: if true, increment current by 1
 */
int match(Parser *p, Token_kind type) {
  if (current(p)->kind == type) {
    advance(p);
    return 1;
  }
  return 0;
}

int equals_any(Token_kind kind, size_t num, ...) {
  va_list args;
  va_start(args, num);

  for (int i = 0; i < num; i++) {
    if (kind == va_arg(args, Token_kind)) {
      return 1;
    }
  }

  va_end(args);
  return 0;
}

/* Return: Equivalent NodeKind literals from Token_kind
 *
 */
NodeKind token_literal_to_node_literal(Token_kind tokKind) {
  switch (tokKind) {
  case TOKEN_STRING:
    return NODE_STRING_LITERAL;
    break;
  case TOKEN_FLOAT:
    return NODE_FLOAT_LITERAL;
    break;
  case TOKEN_NUMBER:
    return NODE_INT_LITERAL;
    break;
  case TOKEN_SYMBOL:
    return NODE_VARIABLE;
    break;

  default:
    return NODE_VOID_LITERAL;
    break;
  }
}

/* Return: Equivalent NodeKind types from Token_kind
 *
 */
NodeKind token_type_to_node_type(Token_kind tokKind) {
  switch (tokKind) {
  case TOKEN_STRING_TYPE:
    return NODE_TYPE_STRING;
    break;
  case TOKEN_FLOAT_TYPE:
    return NODE_TYPE_FLOAT;
    break;
  case TOKEN_VOID_TYPE:
    return NODE_TYPE_VOID;
    break;
  case TOKEN_INT_TYPE:
    return NODE_TYPE_INT;
    break;
  default:
    safe_quit("Token literal dont match any valid options");
    return -1;
    break;
  }
}

/* Return: 1 if 'type' matches with current token.
 * Note: consume the current token if matches.
 */
int expect(Parser *p, Token_kind type, const char *msg) {
  if (current(p)->kind == type) {
    advance(p);
    return 1;
  }
  printf("[ERROR] Parse error at token '%.*s': %s\n", (int)current(p)->text_len,
         current(p)->text, msg);
  safe_quit("Expected token dont match current token");
  return 0;
}

AstNode *parse_expression(Parser *p) {
  // printf("expr\n");
  Token *tok = consume(p);

  // general method, using union to read data
  AstNode *node = malloc(sizeof(AstNode));
  node->left = NULL;
  node->right = NULL;
  node->kind = token_literal_to_node_literal(tok->kind);

  char *val = malloc(sizeof(char) * tok->text_len);

  switch (tok->kind) {
  case TOKEN_NUMBER:
    strncpy(val, tok->text, tok->text_len);
    val[tok->text_len] = '\0';
    node->literal._int = atoi(val);
    free(val);
    return node;
  case TOKEN_FLOAT:
    strncpy(val, tok->text, tok->text_len);
    val[tok->text_len] = '\0';
    node->literal._float = atof(val);
    free(val);
    return node;
  case TOKEN_STRING:
    strncpy(val, tok->text, tok->text_len);
    val[tok->text_len] = '\0';
    node->literal._string = val;
    return node;
  case TOKEN_SYMBOL:
    strncpy(val, tok->text, tok->text_len);
    val[tok->text_len] = '\0';
    node->literal._var = val;
    return node;
  default:
    // should prob goto 'safe-quit' or smth
    safe_quit("Token literal dont match any valid options");
    return NULL;
  }

  printf("[ERROR] Expected number or variable in expression, got %*.s\n",
         (int)tok->text_len, tok->text);
  safe_quit("Expected number or variable in expression");
  return NULL;
}

// declaration
//  |    |
// type  variable + ; or assignment;
//
// declaration: type ID ('=' expr)
AstNode *parse_declaration(Parser *p) {
  // printf("declaration\n");
  Token *typeTok = consume(p);

  if (current(p)->kind != TOKEN_SYMBOL) {
    printf("[ERROR] Expected symbol\n");
    safe_quit("Expected symbol");
    return NULL;
  }

  // left node
  AstNode *typeNode = malloc(sizeof(AstNode));

  typeNode->kind = token_type_to_node_type(typeTok->kind);
  typeNode->left = NULL;
  typeNode->right = NULL;

  char *ty = malloc(sizeof(char) * typeTok->text_len);
  strncpy(ty, typeTok->text, typeTok->text_len);
  ty[typeTok->text_len] = '\0';
  typeNode->type.type_name = ty;

  // right node
  // variable | assignment
  AstNode *right = NULL;
  if (peek(p, 1)->kind == TOKEN_EQUALS) {
    right = parse_assignment(p);
  } else {
    right = malloc(sizeof(AstNode));
    Token *symTok = consume(p);
    right->kind = NODE_VARIABLE;
    right->left = NULL;
    right->right = NULL;
    char *sym = malloc(sizeof(char) * symTok->text_len);
    strncpy(sym, symTok->text, symTok->text_len);
    sym[symTok->text_len] = '\0';
    right->variable.name = sym;
  }

  AstNode *node = malloc(sizeof(AstNode));
  node->kind = NODE_DECLARATION;
  node->left = typeNode;
  node->right = right;

  return node;
}

AstNode *parse_assignment(Parser *p) {
  // printf("assignment\n");
  Token *nameTok = current(p);
  if (!expect(p, TOKEN_SYMBOL, "Expected identifier"))
    return NULL;
  Token *assignTok = current(p);
  if (!expect(p, TOKEN_EQUALS, "Expected '='"))
    return NULL;
  AstNode *value = parse_expression(p);

  AstNode *node = malloc(sizeof(AstNode));
  AstNode *var = malloc(sizeof(AstNode));
  node->kind = NODE_ASSIGNMENT;
  node->right = value;

  char *assign = malloc(sizeof(char) * assignTok->text_len);
  strncpy(assign, assignTok->text, assignTok->text_len);
  assign[assignTok->text_len] = '\0';
  node->assign.assignment_type = assign;

  var->kind = NODE_VARIABLE;
  var->left = NULL;
  var->right = NULL;
  char *name = malloc(sizeof(char) * nameTok->text_len);
  strncpy(name, nameTok->text, nameTok->text_len);
  name[nameTok->text_len] = '\0';

  var->variable.name = name;

  node->left = var;
  return node;
}

AstNode *parse_variable_printing(Parser *p) {
  Token *nameTok = current(p);
  AstNode *var = malloc(sizeof(AstNode));
  var->kind = NODE_VARIABLE;
  var->left = NULL;
  var->right = NULL;
  char *name = malloc(sizeof(char) * nameTok->text_len);
  strncpy(name, nameTok->text, nameTok->text_len);
  name[nameTok->text_len] = '\0';

  var->variable.name = name;
  return var;
}

AstNode *parse_statement(Parser *p) {
  Token *tok = current(p);

  if (equals_any(tok->kind, 4, TOKEN_INT_TYPE, TOKEN_FLOAT_TYPE,
                 TOKEN_STRING_TYPE, TOKEN_VOID_TYPE)) {
    return parse_declaration(p);
  }

  if (tok->kind == TOKEN_SYMBOL) {
    if (peek(p, 1)->kind == TOKEN_EQUALS) {
      return parse_assignment(p);
    }

    return parse_variable_printing(p);

    printf("[ERROR] Unexpected expression statement\n");
    safe_quit("Unexpected expression statement");
    return NULL;
  }

  printf("[ERROR] Unexpected token '%.*s' at start of statement\n",
         (int)tok->text_len, tok->text);

  safe_quit("Unexpected token");
  return NULL;
}

Parser parser_new(Token *arr, size_t size) {
  Parser parser = {0};
  parser.tokens = arr;
  parser.count = size;
  parser.current = 0;

  return parser;
}

void helper_print_ast(AstNode *node, size_t depth) {
  for (int i = 0; i < depth; i++) {
    // printf("%lu ", depth);
    printf("- ");
  }

  printf("%s ", node_kind_to_name(node->kind));
  switch (node->kind) {
  case NODE_TYPE_INT:
    printf("1.type = '%s'\n", node->type.type_name);
    break;
  case NODE_TYPE_FLOAT:
    printf("2.type = '%s'\n", node->type.type_name);
    break;
  case NODE_TYPE_STRING:
    printf("3.type = '%s'\n", node->type.type_name);
    break;
  case NODE_TYPE_VOID:
    printf("3.type = '%s'\n", node->type.type_name);
    break;
  case NODE_VARIABLE:
    printf(".name = '%s'\n", node->variable.name);
    break;
  case NODE_ASSIGNMENT:
    printf("assignment_type = '%s'\n", node->assign.assignment_type);
    break;
  case NODE_DECLARATION:
    printf("\n");
    break;
  case NODE_INT_LITERAL:
    printf("_int = '%d'\n", node->literal._int);
    break;
  case NODE_FLOAT_LITERAL:
    printf("_float = '%f'\n", node->literal._float);
    break;
  case NODE_STRING_LITERAL:
    printf("_string = '%s'\n", node->literal._string);
    break;
  case NODE_VOID_LITERAL:
    printf("_void = '%d'\n", node->literal._x);
    break;
  }

  depth++;
  if (node->left != NULL) {
    printf("'%s-d%lu' left-child-> ", node_kind_to_name(node->kind), depth);
    helper_print_ast(node->left, depth);
  }
  if (node->right != NULL) {
    printf("'%s-d%lu' right-child-> ", node_kind_to_name(node->kind), depth);
    helper_print_ast(node->right, depth);
  }
}

void print_ast(AstNode *node) { helper_print_ast(node, 0); }

const char *node_kind_to_name(NodeKind kind) {
  switch (kind) {
  case NODE_DECLARATION:
    return "<DECLARATION>";
  case NODE_TYPE_INT:
    return "<TYPE_INT>";
  case NODE_TYPE_FLOAT:
    return "<TYPE_FLOAT>";
  case NODE_TYPE_STRING:
    return "<TYPE_STRING>";
  case NODE_TYPE_VOID:
    return "<TYPE_VOID>";
  case NODE_INT_LITERAL:
    return "<INT_LITERAL>";
  case NODE_FLOAT_LITERAL:
    return "<FLOAT_LITERAL>";
  case NODE_STRING_LITERAL:
    return "<STRING_LITERAL>";
  case NODE_VOID_LITERAL:
    return "<VOID_LITERAL>";
  case NODE_VARIABLE:
    return "<VARIABLE>";
  case NODE_ASSIGNMENT:
    return "<ASSIGNMENT>";
  default:
    return "<INVALID>";
  }
}

void free_memory() { return; }

void safe_quit(char *reason) {
  printf("[PARSER] Early quitting due to error: %s\n", reason);
  free_memory();
  exit(-1);
}
