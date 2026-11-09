#ifndef LEXER_H
#define LEXER_H

#include <stddef.h>
#include <stdbool.h>

typedef enum TokenType{
    // control tokens
    TOKEN_EOF,
    TOKEN_ERROR,

    // literals and identifiers
    TOKEN_IDENT, TOKEN_INT,
    TOKEN_STR, TOKEN_ARR,
    TOKEN_VEC3, TOKEN_FLOAT,

    // keywords
    TOKEN_LET, TOKEN_DEF, TOKEN_IF,
    TOKEN_ELSE, TOKEN_RETURN,

    // one or more character operators
    TOKEN_EQUAL, TOKEN_EQUAL_EQUAL,
    TOKEN_BANG, TOKEN_BANG_EQUAL,
    TOKEN_LESS, TOKEN_LESS_EQUAL,
    TOKEN_GREATER, TOKEN_GREATER_EQUAL,

    // single character symbols
    TOKEN_LEFT_PAREN, TOKEN_RIGHT_PAREN,
    TOKEN_PLUS, TOKEN_MINUS,
    TOKEN_STAR, TOKEN_SLASH,
    TOKEN_COMMA, TOKEN_SEMICOLON,
} token_type_t;

typedef struct Token {
    const char *literal;
    size_t position;
    size_t line_number;
    size_t length;
    token_type_t type;
} token_t;

typedef struct LexerState {
    const char *source;
    size_t token_start;
    size_t current_char;
    size_t line_number;
} lexer_t;

// Initializes a new lexer instance with given source string
lexer_t lexer_init(const char *source);

/**
 * Scans and returns the next token on demand.
 * This is the primary function called repeatedly by the parser.
 */
token_t lexer_next_token(lexer_t *lexer);

// Helper to check if two token text literals match.
bool token_matches(token_t token, const char *expected);

#endif
