#include "munit.h"
#include "../include/snekobject.h"
#include "../include/vm.h"

static void *test_setup(const MunitParameter params[], void *user_data) {
    (void)params;
    (void)user_data;

    vm_t *vm = vm_new();
    return vm;
}

static void test_teardown(void *fixture) {
    vm_t *vm = (vm_t *)fixture;
    if (vm != NULL) {
        vm_free(vm);
    }
}

static MunitResult test_snek_add(const MunitParameter params[], void *data) {
    (void)params;
    vm_t *vm = (vm_t *)data;

    snek_object_t *int_obj = new_snek_integer(vm, 9);
    snek_object_t *float_obj = new_snek_float(vm, 5.2f);
    snek_object_t *str_obj = new_snek_string(vm, "hello snek");
    snek_object_t *vec_obj = new_snek_vector3(vm, int_obj, float_obj, str_obj);

    snek_object_t *arr_obj = new_snek_array(vm, 2);
    set_array_value(arr_obj, 0, int_obj);
    set_array_value(arr_obj, 1, float_obj);

    // add ints, strings, floats only
    snek_object_t *new_int = snek_add(vm, int_obj, int_obj);
    snek_object_t *new_float = snek_add(vm, float_obj, float_obj);
    snek_object_t *new_str = snek_add(vm, str_obj, str_obj);

    // add int+float, float+int
    snek_object_t *float_int_plus_float = snek_add(vm, int_obj, float_obj);
    snek_object_t *float_float_plus_int = snek_add(vm, float_obj, int_obj);

    // add 2 vectors
    snek_object_t *vec_a = new_snek_vector3(vm, int_obj, int_obj, int_obj);
    snek_object_t *vec_b = new_snek_vector3(vm, float_obj, float_obj, float_obj);

    snek_object_t *new_vec3 = snek_add(vm, vec_a, vec_b);

    // incompatible types
    snek_object_t *incompatible_result1 = snek_add(vm, int_obj, str_obj);
    snek_object_t *incompatible_result2 = snek_add(vm, str_obj, arr_obj);

    // unsupported types for now
    snek_object_t *new_arr = snek_add(vm, arr_obj, arr_obj);

    munit_assert_ptr_not_null(new_int);
    munit_assert_ptr_not_null(new_float);
    munit_assert_ptr_not_null(new_str);
    munit_assert_ptr_not_null(float_float_plus_int);
    munit_assert_ptr_not_null(float_int_plus_float);
    munit_assert_ptr_not_null(new_vec3);

    munit_assert_int(new_int->kind, ==, INTEGER);
    munit_assert_int(new_float->kind, ==, FLOAT);
    munit_assert_int(new_str->kind, ==, STRING);
    munit_assert_int(float_float_plus_int->kind, ==, FLOAT);
    munit_assert_int(float_int_plus_float->kind, ==, FLOAT);

    snek_vector3_t temp_vec3 = new_vec3->data.v_vector3;
    munit_assert_int(temp_vec3.x->kind, ==, FLOAT);
    munit_assert_int(temp_vec3.y->kind, ==, FLOAT);
    munit_assert_int(temp_vec3.z->kind, ==, FLOAT);

    munit_assert_null(incompatible_result1);
    munit_assert_null(incompatible_result2);
    munit_assert_null(new_arr);


    return MUNIT_OK;
}

static MunitTest tests[] = {
    {"/add_snek_objects", test_snek_add, test_setup, test_teardown, MUNIT_TEST_OPTION_NONE, NULL},
    {NULL, NULL, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL}
};

static const MunitSuite suite = {
    "/snek-objects_addition",
    tests,
    NULL,
    1,
    MUNIT_SUITE_OPTION_NONE
};

int main(int argc, char* argv[]) {
    return munit_suite_main(&suite, NULL, argc, argv);
}
