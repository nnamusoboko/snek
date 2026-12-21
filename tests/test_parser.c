#include <stdlib.h>
#include <stddef.h>
#include "munit.h"
#include "../include/parser.h"


static void *test_setup_lexer(const MunitParameter params[], void *user_data) {
    (void)params;
    (void)user_data;

    char *snek_src_code_str = "let x = 20;\nlet y = \"hello\";";
    lexer_t *lexer = calloc(1, sizeof(*lexer));
    if (lexer == NULL) {
        exit(1);
    }
    *lexer = lexer_init(snek_src_code_str);
    return lexer;
}


static void *test_setup_parser(const MunitParameter params[], void *data) {
    lexer_t *lexer = test_setup_lexer(params, data);
    parser_t *parser = calloc(1, sizeof(*parser));
    munit_assert_not_null(parser);

    *parser =  parser_init(lexer);
    return parser;
}


static void  test_tear_down(void *fixture) {
    free(fixture);
}


static void test_tear_down_parser(void *fixture) {
    parser_t *parser = (parser_t *)fixture;
    if (parser->lexer != NULL) {
        free(parser->lexer);
    }
    free(parser);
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

    return MUNIT_OK;
}


static MunitResult test_ast_new_literal_int(const MunitParameter params[], void *data) {
    (void)params;
    (void)data;

    const char *src_code = "20";
    token_t token = {
        .type = TOKEN_INT,
        .length = 2,
        .start = src_code,
        .line_number = 1
    };

    ast_node_t *node = ast_new_literal(NODE_INT, token);
    munit_assert_not_null(node);

    munit_assert_int(node->kind, ==, NODE_INT);
    munit_assert_int(node->data.token.type, ==, TOKEN_INT);
    munit_assert_int(node->data.token.length, ==, 2);
    munit_assert_memory_equal(2, node->data.token.start, "20");

    ast_free(node);

    return MUNIT_OK;
}


static MunitResult test_ast_new_literal_float(const MunitParameter params[], void *data) {
    (void)params;
    (void)data;

    const char *src_code = "20.5";
    token_t token = {
        .type = TOKEN_FLOAT,
        .length = 4,
        .start = src_code,
        .line_number = 1
    };

    ast_node_t *node = ast_new_literal(NODE_FLOAT, token);
    munit_assert_not_null(node);

    munit_assert_int(node->kind, ==, NODE_FLOAT);
    munit_assert_int(node->data.token.type, ==, TOKEN_FLOAT);
    munit_assert_int(node->data.token.length, ==, 4);
    munit_assert_memory_equal(4, node->data.token.start, "20.5");

    ast_free(node);

    return MUNIT_OK;
}


static MunitResult test_ast_new_literal_str(const MunitParameter params[], void *data) {
    (void)params;
    (void)data;

    const char *snek_src_code = "\"hello\"";
    token_t token = {
        .type = TOKEN_STR,
        .length = 7,
        .start = snek_src_code,
        .line_number = 1
    };

    ast_node_t *node = ast_new_literal(NODE_STR, token);
    munit_assert_not_null(node);

    munit_assert_int(node->kind, ==, NODE_STR);
    munit_assert_int(node->data.token.type, ==, TOKEN_STR);
    munit_assert_int(node->data.token.length, ==, 7);
    munit_assert_memory_equal(7, node->data.token.start, snek_src_code);

    ast_free(node);

    return MUNIT_OK;
}


static MunitResult test_ast_free(const MunitParameter params[], void *data) {
    (void)params;
    (void)data;

    token_t token = {
        .type= TOKEN_INT,
        .start = "203",
        .length= 3,
        .line_number = 1,
        .position = 4
    };

    ast_node_t *node = ast_new_literal(NODE_INT, token);
    munit_assert_ptr_not_null(node);

    ast_free(node); // verify that there is no leak

    return MUNIT_OK;
}


static MunitResult test_parse_stmt(const MunitParameter params[], void *data) {
    (void)params;

    const char *snek_src_code =  "let x = 20 + m;";
    lexer_t lexer = lexer_init(snek_src_code);
    parser_t parser = parser_init(&lexer);

    ast_node_t *node = parse_stmt(&parser);
    ast_node_t *value = node->data.assign.value;
    ast_node_t *left = node->data.assign.value->data.binary.left;
    ast_node_t *right = node->data.assign.value->data.binary.right;

    munit_assert_ptr_not_null(node);
    munit_assert_ptr_not_null(value);
    munit_assert_ptr_not_null(left);
    munit_assert_ptr_not_null(right);

    munit_assert_int(node->data.assign.name.length, ==, 1);
    munit_assert_memory_equal(1, node->data.assign.name.start, "x");
    munit_assert_memory_equal(2, left->data.token.start, "20");
    munit_assert_memory_equal(1, right->data.token.start, "m");

    munit_assert_int(node->kind, ==, NODE_VAR_DECL);
    munit_assert_int(node->data.assign.name.type, ==, TOKEN_IDENT);
    munit_assert_int(value->kind, ==, NODE_ADD);
    munit_assert_int(value->data.binary.op, == , TOKEN_PLUS);
    munit_assert_int(left->kind, ==, NODE_INT);
    munit_assert_int(right->kind, ==, NODE_VAR);

    ast_free(node);

    return MUNIT_OK;
}


static MunitResult test_parse_mul_precedence(const MunitParameter params[], void *data) {
    (void)params;
    (void)data;

    // 1 + 2 * 3  =>  1 + (2 * 3)
    lexer_t lexer = lexer_init("1 + 2 * 3;");
    parser_t parser = parser_init(&lexer);
    ast_node_t *node = parse_stmt(&parser);

    munit_assert_ptr_not_null(node);
    munit_assert_false(parser.had_error);
    munit_assert_int(node->kind, ==, NODE_EXPR_STMT);

    ast_node_t *add = node->data.expr_stmt;
    munit_assert_int(add->kind, ==, NODE_ADD);
    munit_assert_int(add->data.binary.op, ==, TOKEN_PLUS);
    munit_assert_int(add->data.binary.left->kind, ==, NODE_INT);
    munit_assert_memory_equal(1, add->data.binary.left->data.token.start, "1");

    ast_node_t *mul = add->data.binary.right;
    munit_assert_int(mul->kind, ==, NODE_ADD);
    munit_assert_int(mul->data.binary.op, ==, TOKEN_STAR);
    munit_assert_memory_equal(1, mul->data.binary.left->data.token.start, "2");
    munit_assert_memory_equal(1, mul->data.binary.right->data.token.start, "3");

    ast_free(node);
    return MUNIT_OK;
}


static MunitResult test_parse_div_left_assoc(const MunitParameter params[], void *data) {
    (void)params;
    (void)data;

    // a / b * c  =>  (a / b) * c
    lexer_t lexer = lexer_init("a / b * c;");
    parser_t parser = parser_init(&lexer);
    ast_node_t *node = parse_stmt(&parser);

    munit_assert_ptr_not_null(node);
    munit_assert_false(parser.had_error);

    ast_node_t *mul = node->data.expr_stmt;
    munit_assert_int(mul->data.binary.op, ==, TOKEN_STAR);
    munit_assert_memory_equal(1, mul->data.binary.right->data.token.start, "c");

    ast_node_t *div = mul->data.binary.left;
    munit_assert_int(div->kind, ==, NODE_ADD);
    munit_assert_int(div->data.binary.op, ==, TOKEN_SLASH);
    munit_assert_memory_equal(1, div->data.binary.left->data.token.start, "a");
    munit_assert_memory_equal(1, div->data.binary.right->data.token.start, "b");

    ast_free(node);
    return MUNIT_OK;
}


static MunitResult test_parse_mul_missing_operand(const MunitParameter params[], void *data) {
    (void)params;
    (void)data;

    lexer_t lexer = lexer_init("2 * ;");
    parser_t parser = parser_init(&lexer);
    ast_node_t *node = parse_stmt(&parser);

    munit_assert_ptr_null(node);
    munit_assert_true(parser.had_error);

    return MUNIT_OK;
}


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


// static MunitResult test_parse_expr(const MunitParameter params[], void *data) {
//     (void)params;
//     (void)data;

//     ast_node_t *parse_expr(parser_t *parser);
// }




static MunitTest parser_tests[] = {
    {"/parser_init",    test_parser_init,  test_setup_lexer, test_tear_down, MUNIT_TEST_OPTION_NONE, NULL},
    {"/ast_new_literal_int",    test_ast_new_literal_int,  NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL},
    {"/ast_new_literal_float",    test_ast_new_literal_float,  NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL},
    {"/ast_new_literal_str",    test_ast_new_literal_str,  NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL},
    {"/ast_free",    test_ast_free,  NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL},
    {"/parse_stmt",    test_parse_stmt,  test_setup_parser, test_tear_down_parser, MUNIT_TEST_OPTION_NONE, NULL},
    {"/parse_mul_precedence",    test_parse_mul_precedence,  NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL},
    {"/parse_div_left_assoc",    test_parse_div_left_assoc,  NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL},
    {"/parse_mul_missing_operand",    test_parse_mul_missing_operand,  NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL},
    {NULL, NULL, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL}
};


const MunitSuite parser_test_suite = {
    "/parser",
    parser_tests,
    NULL,
    1,
    MUNIT_SUITE_OPTION_NONE
};
