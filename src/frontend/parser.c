#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../../include/parser.h"
#include "../../include/lexer.h"

static ast_node_t *parse_primary(parser_t *parser);
static ast_node_t *parse_mul(parser_t *parser);
static ast_node_t *parse_add(parser_t *parser);

ast_node_t *ast_new_literal(ast_node_kind_t kind, token_t token) {
    ast_node_t *node = calloc(1, sizeof(*node));
    if (node == NULL) {
        fprintf(stderr, "Memory allocation failed new literal node\n");
        return NULL;
    }
    node->kind = kind;
    node->data.token = token;

    return node;
}


ast_node_t *ast_new_binary(token_type_t op, ast_node_t *left, ast_node_t *right) {
    ast_node_t *node = calloc(1, sizeof(*node));
    if (node  == NULL) {
        fprintf(stderr, "Memory allocation failed new binary operation node\n");
        return NULL;
    }
    node->kind = NODE_ADD;
    node->data.binary.op = op;
    node->data.binary.left = left;
    node->data.binary.right = right;

    return node;
}


ast_node_t *ast_new_assign(ast_node_kind_t kind, token_t name, ast_node_t *value) {
    ast_node_t *node = calloc(1, sizeof(*node));
    if (node  == NULL) {
        fprintf(stderr, "Memory allocation failed new assignment node\n");
        return NULL;
    }
    node->kind = kind;
    node->data.assign.name = name;
    node->data.assign.value = value;

    return node;
}


void ast_free(ast_node_t *node) {
    if (node == NULL) {
        return;
    }

    switch(node->kind) {
        case NODE_INT:
        case NODE_FLOAT:
        case NODE_STR:
        case NODE_VAR:
            break;
        case NODE_ADD:
            ast_free(node->data.binary.left);
            ast_free(node->data.binary.right);
            break;
        case NODE_ASSIGN:
        case NODE_VAR_DECL:
            ast_free(node->data.assign.value);
            break;
        case NODE_EXPR_STMT:
            ast_free(node->data.expr_stmt);
            break;
    }
    free(node);
}


void parser_advance(parser_t *parser) {
    parser->current = parser->peek;
    parser->peek = lexer_next_token(parser->lexer);
    if (parser->peek.type == TOKEN_ERROR) {
        parser->had_error = true;
    }
}


parser_t parser_init(lexer_t *lexer) {
    if (lexer == NULL) {
        fprintf(stderr, "Internal compiler error\n");
        abort();
    }

    parser_t parser;
    parser.lexer =lexer;
    parser.had_error = false;
    parser.panic_mode = false;

    parser_advance(&parser);
    parser_advance(&parser);

    return parser;
}


ast_node_t *parse_primary(parser_t *parser) {
    switch(parser->current.type) {
        case TOKEN_INT: {
            token_t token = parser->current;
            parser_advance(parser);
            return ast_new_literal(NODE_INT, token);
        }
        case TOKEN_FLOAT: {
            token_t token = parser->current;
            parser_advance(parser);
            return ast_new_literal(NODE_FLOAT, token);
        }
        case TOKEN_STR: {
            token_t token = parser->current;
            parser_advance(parser);
            return ast_new_literal(NODE_STR, token);
        }
        case TOKEN_IDENT: {
            token_t token = parser->current;
            parser_advance(parser);
            return ast_new_literal(NODE_VAR, token);
        }
        case TOKEN_LEFT_PAREN: {
            parser_advance(parser);
            ast_node_t *node = parse_expr(parser);
            if (parser->current.type != TOKEN_RIGHT_PAREN) {
                fprintf(
                    stderr, "Syntax error at position %zu: expected ')', got '%s'\n",
                    parser->current.position, parser->current.start
                );
            }
            parser_advance(parser);
            return node;
        }
        default:
            return NULL;
    }
}


ast_node_t *parse_mul(parser_t *parser) {
    ast_node_t *left = parse_primary(parser);
    if (left == NULL) {
        return NULL;
    }
    while(parser->current.type == TOKEN_STAR || parser->current.type == TOKEN_SLASH) {
        token_type_t op = parser->current.type;
        parser_advance(parser);
        ast_node_t *right = parse_primary(parser);
        if (right == NULL) {
            parser->had_error = true;
            ast_free(left);
            return NULL;
        }
        ast_node_t *binary = ast_new_binary(op, left, right);
        if (binary == NULL) {
            ast_free(left);
            ast_free(right);
            return NULL;
        }
        left = binary;
    }
    return left;
}


ast_node_t *parse_add(parser_t *parser) {
    ast_node_t *left = parse_mul(parser);
    if (left == NULL) {
        return NULL;
    }
    while(parser->current.type == TOKEN_PLUS || parser->current.type == TOKEN_MINUS) {
        token_type_t op = parser->current.type;
        parser_advance(parser);
        ast_node_t *right = parse_mul(parser);
        if (right == NULL) {
            parser->had_error = true;
            ast_free(left);
            return NULL;
        }
        ast_node_t *binary = ast_new_binary(op, left, right);
        if (binary == NULL) {
            ast_free(left);
            ast_free(right);
            return NULL;
        }
        left = binary;
    }
    return left;
}


ast_node_t *parse_expr(parser_t *parser) {
    ast_node_t *expr = parse_add(parser);
    if (expr == NULL) {
        return NULL;
    }

    if (expr->kind == NODE_VAR && parser->current.type == TOKEN_EQUAL) {
        token_t name = expr->data.token;
        ast_free(expr);
        parser_advance(parser);
        ast_node_t *value = parse_expr(parser);
        return ast_new_assign(NODE_ASSIGN, name, value);
    }
    return expr;
}


ast_node_t *parse_stmt(parser_t *parser) {
    if (parser->current.type == TOKEN_LET) {
        parser_advance(parser); // consume 'let'
        if (parser->current.type != TOKEN_IDENT) {
            parser->had_error = true;
            return NULL;
        }
        token_t name = parser->current;
        parser_advance(parser); // consume indentifier

        if (parser->current.type != TOKEN_EQUAL) {
            parser->had_error = true;
            return NULL;
        }
        parser_advance(parser); // consume '='

        ast_node_t *value = parse_expr(parser);
        if (value == NULL) {
            return NULL;
        }

        if (parser->current.type != TOKEN_SEMICOLON) {
            parser->had_error = true;
            ast_free(value);
            return NULL;
        }
        parser_advance(parser); // consume ';'
        ast_node_t *decl = ast_new_assign(NODE_VAR_DECL, name, value);
        if (decl == NULL) {
            ast_free(value);
            return NULL;
        }
        return decl;
    }

    ast_node_t *expr = parse_expr(parser);
    if (expr == NULL) {
        return NULL;
    }

    if (parser->current.type != TOKEN_SEMICOLON) {
        parser->had_error = true;
        ast_free(expr);
        return NULL;
    }
    parser_advance(parser); // consume ';'
    ast_node_t *node = calloc(1, sizeof(*node));
    if (node == NULL) {
        ast_free(expr);
        return NULL;
    }
    node->kind = NODE_EXPR_STMT;
    node->data.expr_stmt = expr;
    return node;
}
