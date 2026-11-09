#include "munit.h"
#include "../include/lexer.h"

static MunitResult test_lexer_init(const MunitParameter params[], void *data) {
    (void)params;
    (void)data;

    const char *source = "l = 20;";
    lexer_t lexer = lexer_init(source);

    munit_assert_string_equal(lexer.source, source);
    munit_assert_int(lexer.current_char, ==, 0);
    munit_assert_int(lexer.line_number, ==, 1);
    munit_assert_int(lexer.token_start,  ==, 0);

    return MUNIT_OK;
}

static MunitResult test_lexer_basic_tokens(const MunitParameter params[], void *data) {
    (void)params;
    (void)data;

    const char *source = "let x = 42 + 3.12;";
    lexer_t lexer = lexer_init(source);

    token_t t1 = lexer_next_token(&lexer);
    munit_assert_int(t1.type, ==, TOKEN_LET);

    token_t t2 = lexer_next_token(&lexer);
    munit_assert_int(t2.type, ==, TOKEN_IDENT);
    munit_assert_int(t2.length, ==, 1);

    token_t t3 = lexer_next_token(&lexer);
    munit_assert_int(t3.type, ==, TOKEN_EQUAL);

    token_t t4 = lexer_next_token(&lexer);
    munit_assert_int(t4.type, ==, TOKEN_INT);

    token_t t5 = lexer_next_token(&lexer);
    munit_assert_int(t5.type, ==, TOKEN_PLUS);

    token_t t6 = lexer_next_token(&lexer);
    munit_assert_int(t6.type, ==, TOKEN_FLOAT);

    token_t t7 = lexer_next_token(&lexer);
    munit_assert_int(t7.type, ==, TOKEN_SEMICOLON);

    token_t t8 = lexer_next_token(&lexer);
    munit_assert_int(t8.type, ==, TOKEN_EOF);

    return MUNIT_OK;
}

static MunitTest lexer_tests[] = {
    {"/lexer_init", test_lexer_init, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL},
    {"/basic_tokens", test_lexer_basic_tokens, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL},
    {NULL, NULL, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL}
};

const MunitSuite lexer_suite = {
    "lexer",
    lexer_tests,
    NULL,
    1,
    MUNIT_SUITE_OPTION_NONE
};
