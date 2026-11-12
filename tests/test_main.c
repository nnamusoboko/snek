#include "munit.h"

extern const MunitSuite create_objects_suite;
extern const MunitSuite compute_suite;
extern const MunitSuite gc_suite;
extern const MunitSuite lexer_suite;
extern const MunitSuite parser_test_suite;

int main(int argc, char *argv[]) {
    MunitSuite child_suites[] = {
        create_objects_suite,
        compute_suite,
        gc_suite,
        lexer_suite,
        parser_test_suite,
        { NULL, NULL, NULL, 0, MUNIT_SUITE_OPTION_NONE }
    };

    MunitSuite master_suite = {
        "",
        NULL,
        child_suites,
        1,
        MUNIT_SUITE_OPTION_NONE
    };

    return munit_suite_main(&master_suite, NULL, argc, argv);
}
