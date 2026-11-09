#include "../../include/lexer.h"
#include <stdbool.h>
#include <string.h>


char advance(lexer_t *lexer);
char peek(lexer_t *lexer);
char peek_next(lexer_t *lexer);
bool match(lexer_t *lexer, char expected);
void skip_whitespace(lexer_t *lexer);
bool is_at_end(lexer_t *lexer);
token_t make_token(lexer_t *lexer, token_type_t type);


lexer_t lexer_init(char *source) {
    return (lexer_t){
        .current_char = 0,
        .source = source,
        .line_number = 1,
        .token_start = 0
    };
}


char advance(lexer_t *lexer) {
    return lexer->source[lexer->current_char++];
}


char peek(lexer_t *lexer) {
    return lexer->source[lexer->current_char];
}


char peek_next(lexer_t *lexer) {
    if (is_at_end(lexer)) return '\0';
    return lexer->source[lexer->current_char + 1];
}


bool match(lexer_t *lexer, char expected) {
    if (is_at_end(lexer)) return false;
    if (lexer->source[lexer->current_char] != expected) return false;
    lexer->current_char++;
    return true;
}


void skip_whitespace(lexer_t *lexer) {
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

bool is_at_end(lexer_t *lexer) {
    return lexer->source[lexer->current_char] == '\0';
}


token_t make_token(lexer_t *lexer, token_type_t type) {
    token_t token;
    token.type = type;
    token.literal = &lexer->source[lexer->token_start];
    token.line_number = lexer->line_number;
    token.length = lexer->current_char - lexer->token_start;
    token.position = lexer->token_start;
    return token;
}


token_t error_token(lexer_t *lexer, const char *message) {
    token_t token;
    token.type = TOKEN_ERROR;
    token.literal = message;
    token.line_number = lexer->line_number;
    token.length = strlen(message);
    token.position = lexer->token_start;
    return token;
}
