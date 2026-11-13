#include "munit.h"
#include "../include/parser.h"
#include <stdlib.h>


static void *test_setup(const MunitParameter params[], void *user_data) {
    (void)params;
    (void)user_data;

    char *src_code_str = "let x = 20;";
    lexer_t *lexer = calloc(1, sizeof(*lexer));
    *lexer = lexer_init(src_code_str);
    return lexer;
}


void static test_tear_down(void *fixture) {
    free(fixture);
}


static MunitResult test_parser_init(const MunitParameter params[], void *data) {
    (void)params;

    lexer_t *lexer = (lexer_t *)data;
    parser_t parser = parser_init(lexer);

    munit_assert_ptr_equal(parser.lexer, lexer);
    munit_assert_false(parser.panic_mode);
    munit_assert_false(parser.had_error);

    munit_assert_int(parser.current.length, ==, 3);
    munit_assert_memory_equal(3, parser.current.start, "let");

    munit_assert_int(parser.peek.length, ==, 1);
    munit_assert_memory_equal(1, parser.peek.start, "x");


    // munit_assert_string_equal(parser.peek.start, "x");

    return MUNIT_OK;
}


// static MunitResult test_ast_new_literal(const MunitParameter params[], void *data) {
//     (void)params;
//     (void)data;

//     ast_node_t *ast_new_literal(ast_node_kind_t kind, token_t token);
// }


// static MunitResult test_ast_new_binary(const MunitParameter params[], void *data) {
//     (void)params;
//     (void)data;

//     ast_node_t *ast_new_binary(token_type_t op, ast_node_t *left, ast_node_t *right);
// }

// static MunitResult test_ast_new_assign(const MunitParameter params[], void *data) {
//     (void)params;
//     (void)data;

//     ast_node_t *new_new_assign(ast_node_kind_t kind, token_t name, ast_node_t *value);
// }


// static MunitResult test_parse_stmt(const MunitParameter params[], void *data) {
//     (void)params;
//     (void)data;

//     ast_node_t *parse_stmt(parser_t *parser);
// }


// static MunitResult test_parse_expr(const MunitParameter params[], void *data) {
//     (void)params;
//     (void)data;

//     ast_node_t *parse_expr(parser_t *parser);
// }


// static MunitResult test_ast_free(const MunitParameter params[], void *data) {
//     (void)params;
//     (void)data;

//     void ast_free(ast_node_t *node);
// }


static MunitTest parser_tests[] = {
    {"/parser_init",    test_parser_init,  test_setup, test_tear_down, MUNIT_TEST_OPTION_NONE, NULL},
    {NULL, NULL, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL}
};


const MunitSuite parser_test_suite = {
    "/parser",
    parser_tests,
    NULL,
    1,
    MUNIT_SUITE_OPTION_NONE
};
