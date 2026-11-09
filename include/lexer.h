#ifndef LEXER_H
#define LEXER_H

typedef enum TokenType{
    TOKEN_EOF,
    TOKEN_ILLEGAL,

    TOKEN_IDENT,
    TOKEN_INT,
    TOKEN_STR,
    TOKEN_ARR,
    TOKEN_VEC3,
    TOKEN_FLOAT,

    TOKEN_ASSIGN,
    TOKEN_PLUS,
    TOKEN_SLASH,
    TOKEN_ASTERISK,

    TOKEN_LPAREN,
    TOKEN_RPAREN,

    TOKEN_LBRACE,
    TOKEN_RBRACE
} token_type_t;

typedef struct Token {
    token_type_t type;
    const char *literal;
    int position;
} token_t;

typedef struct LexerState {
    int token_start;
    int current_char;
    int line_number;
    char *source;
} lstate_t;


#endif
