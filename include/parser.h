#ifndef PARSER_H
#define  PARSER_H

#include <stddef.h>
#include <stdbool.h>
#include "lexer.h"


typedef struct AstNode ast_node_t;

typedef enum NodeType {
    NODE_INT,       // Integer literal (e.g 42)
    NODE_FLOAT,     // Float literal (e.g 3.14)
    NODE_STR,       // String literal (e.g "hello")
    NODE_VAR,       // Variable identifier reference (e.g x)
    NODE_ADD,       // Binary addition (+), subtraction (-)`, etc.
    NODE_ASSIGN,    // Variable assignment (x = expr)
    NODE_VAR_DECL,  // Variable declaration (let x = expr)
    NODE_EXPR_STMT  // Wrapper for standalone statement (expr;)`:
} ast_node_kind_t;


typedef  struct BinaryOperationNode {
    token_type_t op;
    ast_node_t *left;
    ast_node_t *right;
} ast_binary_t;


typedef struct AstAssignment {
    token_t name;
    ast_node_t *value;
} ast_assign_t;


typedef union AstNodeData {
    token_t token;
    ast_binary_t binary;
    ast_assign_t assign;
    ast_node_t *expr_stmt;
} ast_node_data_t;


typedef struct AstNode {
    ast_node_kind_t kind;
    ast_node_data_t data;
} ast_node_t;


typedef struct ParserState {
    lexer_t *lexer;
    token_t current;
    token_t peak;
    bool had_error;
    bool panic_mode;
} parser_t;


parser_t parser_init(lexer_t *lexer);
ast_node_t *parse_stmt(parser_t *parser);
ast_node_t *parse_expr(parser_t *parser);

ast_node_t *ast_new_literal(ast_node_kind_t kind, token_t token);
ast_node_t *ast_new_binary(token_type_t op, ast_node_t *left, ast_node_t *right);
ast_node_t *new_new_assign(ast_node_kind_t kind, token_t name, ast_node_t *value);

void ast_free(ast_node_t *node);

#endif
