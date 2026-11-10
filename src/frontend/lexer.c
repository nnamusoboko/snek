#include <ctype.h>
#include <stdbool.h>
#include <string.h>
#include "../../include/lexer.h"


static char advance(lexer_t *lexer);
static char peek(lexer_t *lexer);
static char peek_next(lexer_t *lexer);
static bool match(lexer_t *lexer, char expected);
static void skip_whitespace(lexer_t *lexer);
static bool is_at_end(lexer_t *lexer);
static token_t make_token(lexer_t *lexer, token_type_t type);
static token_type_t identifier_type(lexer_t *lexer);
static token_type_t check_keyword( lexer_t *lexer, size_t start, size_t length, const char *rest, token_type_t type);


lexer_t lexer_init(const char *source) {
    return (lexer_t){
        .current_char = 0,
        .source = source,
        .line_number = 1,
        .start = 0
    };
}


static char advance(lexer_t *lexer) {
    return lexer->source[lexer->current_char++];
}


static char peek(lexer_t *lexer) {
    return lexer->source[lexer->current_char];
}


static char peek_next(lexer_t *lexer) {
    if (is_at_end(lexer)) return '\0';
    return lexer->source[lexer->current_char + 1];
}


static bool match(lexer_t *lexer, char expected) {
    if (is_at_end(lexer)) return false;
    if (lexer->source[lexer->current_char] != expected) return false;
    lexer->current_char++;
    return true;
}


static void skip_whitespace(lexer_t *lexer) {
    while (true) {
        char c = peek(lexer);
        switch(c) {
            case ' ':
            case '\r':
            case '\t':
                advance(lexer);
                break;
            case '\n':
                lexer->line_number++;
                advance(lexer);
                break;
            case '#':
                while (peek(lexer) != '\n' && !is_at_end(lexer)) {
                    advance(lexer);
                }
                break;
            default:
                return;

        }
    }
}


static bool is_at_end(lexer_t *lexer) {
    return lexer->source[lexer->current_char] == '\0';
}


static token_t make_token(lexer_t *lexer, token_type_t type) {
    token_t token;
    token.type = type;
    token.start = &lexer->source[lexer->start];
    token.line_number = lexer->line_number;
    token.length = lexer->current_char - lexer->start;
    token.position = lexer->start;
    return token;
}


static token_t error_token(lexer_t *lexer, const char *message) {
    token_t token;
    token.type = TOKEN_ERROR;
    token.start = message;
    token.line_number = lexer->line_number;
    token.length = strlen(message);
    token.position = lexer->start;
    return token;
}


static token_t string_token(lexer_t *lexer) {
    while (peek(lexer) != '"' && !is_at_end(lexer)) {
        if (peek(lexer) == '\n') lexer->line_number++;
        advance(lexer);
    }

    if (is_at_end(lexer)) {
        return error_token(lexer, "Unterminated string");
    }

    advance(lexer);
    return make_token(lexer, TOKEN_STR);
}


static token_t number_token(lexer_t *lexer) {
    while (isdigit((unsigned char)peek(lexer))) {
        advance(lexer);
    }

    if (peek(lexer) == '.' && isdigit((unsigned char)peek_next(lexer))) {
        advance(lexer);

        while(isdigit((unsigned char)peek(lexer))) {
            advance(lexer);
        }
        return make_token(lexer, TOKEN_FLOAT);
    }
    return make_token(lexer, TOKEN_INT);
}


static token_type_t check_keyword(
    lexer_t *lexer,
    size_t start,
    size_t length,
    const char *rest,
    token_type_t type
) {
    size_t curent_token_len = lexer->current_char - lexer->start;
    size_t expected_total_len = start + length;
    int is_match = memcmp(lexer->source + lexer->start + start, rest, length);

    if (curent_token_len == expected_total_len && is_match == 0) {
        return type;
    }
    return TOKEN_IDENT;
}


static token_type_t identifier_type(lexer_t *lexer) {
    switch(lexer->source[lexer->start]) {
        case 'd': return check_keyword(lexer, 1, 2, "ef", TOKEN_DEF);
        case 'e': return check_keyword(lexer, 1, 3, "lse", TOKEN_ELSE);
        case 'i': return check_keyword(lexer, 1, 1, "f", TOKEN_IF);
        case 'l': return check_keyword(lexer, 1, 2, "et", TOKEN_LET);
        case 'r': return check_keyword(lexer, 1, 5, "eturn", TOKEN_RETURN);
    }
    return TOKEN_IDENT;
}


static token_t identifier_token(lexer_t *lexer) {
    while(isalnum((unsigned char)peek(lexer)) || peek(lexer) == '_') {
        advance(lexer);
    }
    return make_token(lexer, identifier_type(lexer));
}


token_t lexer_next_token(lexer_t *lexer) {
    skip_whitespace(lexer);

    lexer->start = lexer->current_char;
    if (is_at_end(lexer)) {
        return make_token(lexer, TOKEN_EOF);
    }

    char c = advance(lexer);
    if (isalpha((unsigned char)c) || c == '_') return identifier_token(lexer);
    if (isdigit((unsigned char)c)) return number_token(lexer);

    switch(c) {
        case '(': return make_token(lexer, TOKEN_LEFT_PAREN);
        case ')': return make_token(lexer, TOKEN_RIGHT_PAREN);
        case '+': return make_token(lexer, TOKEN_PLUS);
        case '-': return make_token(lexer, TOKEN_MINUS);
        case '*': return make_token(lexer, TOKEN_STAR);
        case '/': return make_token(lexer, TOKEN_SLASH);
        case ',': return make_token(lexer, TOKEN_COMMA);
        case ';': return make_token(lexer, TOKEN_SEMICOLON);

        case '=':
            return make_token(lexer, (match(lexer, '=') ? TOKEN_EQUAL_EQUAL : TOKEN_EQUAL));
        case '!':
            return make_token(lexer, (match(lexer, '=') ? TOKEN_BANG_EQUAL : TOKEN_BANG));
        case '<':
            return make_token(lexer, (match(lexer, '=') ? TOKEN_LESS_EQUAL : TOKEN_LESS));
        case '>':
            return make_token(lexer, (match(lexer, '=') ? TOKEN_GREATER_EQUAL : TOKEN_GREATER));

        case '"':
            return string_token(lexer);
    }
    return error_token(lexer, "Unexpected character\n");
}


bool token_matches(token_t token, const char *expected) {
    if (strlen(expected) != token.length) return false;
    return memcmp(token.start, expected, token.length) == 0;
}
