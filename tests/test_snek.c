#include "munit.h"
#include "../snekobject.h"

static MunitResult test_snek_object_creation(const MunitParameter params[], void *data) {
    (void)params;
    (void)data;

    snek_object_t *obj = new_snek_object();
    munit_assert_ptr_not_null(obj);
    munit_assert_int(obj->refcount, ==, 1);

    refcount_dec(obj);
    return MUNIT_OK;
}

static MunitResult test_integer_obj_creation(const MunitParameter params[], void *data) {
    (void)params;
    (void)data;

    snek_object_t *obj = new_snek_integer(9);
    munit_assert_ptr_not_null(obj);
    munit_assert_int(obj->kind, ==, INTEGER);
    munit_assert_int(obj->data.v_int, ==, 9);
    munit_assert_int(obj->refcount, ==, 1);

    refcount_dec(obj);
    return MUNIT_OK;
}

static MunitResult test_float_obj_creation(const MunitParameter params[], void *data) {
    (void)params;
    (void)data;

    snek_object_t *obj = new_snek_float(9.0f);
    munit_assert_ptr_not_null(obj);
    munit_assert_int(obj->kind, ==, FLOAT);
    munit_assert_double_equal(obj->data.v_float, 9.0, 5);
    munit_assert_int(obj->refcount, ==, 1);

    refcount_dec(obj);
    return MUNIT_OK;
}

static MunitResult test_string_obj_creation(const MunitParameter params[], void *data) {
    (void)params;
    (void)data;

    snek_object_t *obj = new_snek_string("Hello snek");
    munit_assert_ptr_not_null(obj);
    munit_assert_int(obj->kind, ==, STRING);
    munit_assert_string_equal(obj->data.v_string, "Hello snek");
    munit_assert_int(obj->refcount, ==, 1);

    refcount_dec(obj);
    return MUNIT_OK;
}

static MunitResult test_array_obj_creation(const MunitParameter params[], void *data) {
    (void)params;
    (void)data;

    snek_object_t *obj1 = new_snek_array(2);
    snek_object_t *obj2 = new_snek_integer(90);
    snek_object_t *obj3 = new_snek_float(20.7f);

    set_array_value(obj1, 0, obj2);
    set_array_value(obj1, 1, obj3);
    snek_object_t **arr = obj1->data.v_array.elements;

    munit_assert_ptr_not_null(obj1);
    munit_assert_int(obj1->kind, ==, ARRAY);
    munit_assert_int(obj1->data.v_array.size, ==, 2);
    munit_assert_ptr_not_null(arr);
    munit_assert_ptr_not_null(arr[0]);
    munit_assert_ptr_not_null(arr[1]);
    munit_assert_int(obj1->refcount, ==, 1);

    refcount_dec(obj2);
    refcount_dec(obj3);
    refcount_dec(obj1);
    return MUNIT_OK;
}

static MunitResult test_vector3_obj_creation(const MunitParameter params[], void *data) {
   (void)params;
   (void)data;

   snek_object_t *x = new_snek_integer(78);
   snek_object_t *y = new_snek_float(7.8f);
   snek_object_t *z = new_snek_string("Hello snek");

   snek_object_t *vec3 = new_snek_vector3(x, y, z);
   snek_vector3_t vec = vec3->data.v_vector3;

   munit_assert_ptr_not_null(vec3);
   munit_assert_int(vec3->kind, ==, VECTOR3);
   munit_assert_ptr_not_null(vec3);
   munit_assert_ptr_not_null(vec.x);
   munit_assert_ptr_not_null(vec.y);
   munit_assert_ptr_not_null(vec.z);

   refcount_dec(x);
   refcount_dec(y);
   refcount_dec(z);
   refcount_dec(vec3);
   return MUNIT_OK;
}

static MunitResult test_snek_add(const MunitParameter params[], void *data) {
    (void)params;
    (void)data;

    snek_object_t *int_obj = new_snek_integer(9);
    snek_object_t *float_obj = new_snek_float(5.2f);
    snek_object_t *str_obj = new_snek_string("hello snek");
    snek_object_t *vec_obj = new_snek_vector3(int_obj, float_obj, str_obj);

    snek_object_t *arr_obj = new_snek_array(2);
    set_array_value(arr_obj, 0, int_obj);
    set_array_value(arr_obj, 1, float_obj);

    // add ints, strings, floats only
    snek_object_t *new_int = snek_add(int_obj, int_obj);
    snek_object_t *new_float = snek_add(float_obj, float_obj);
    snek_object_t *new_str = snek_add(str_obj, str_obj);

    // add int+float, float+int
    snek_object_t *float_int_plus_float = snek_add(int_obj, float_obj);
    snek_object_t *float_float_plus_int = snek_add(float_obj, int_obj);

    // add 2 vectors
    snek_object_t *vec_a = new_snek_vector3(int_obj, int_obj, int_obj);
    snek_object_t *vec_b = new_snek_vector3(float_obj, float_obj, float_obj);

    snek_object_t *new_vec3 = snek_add(vec_a, vec_b);

    // incompatible types
    snek_object_t *incompatible_result1 = snek_add(int_obj, str_obj);
    snek_object_t *incompatible_result2 = snek_add(str_obj, arr_obj);

    // unsupported types for now
    snek_object_t *new_arr = snek_add(arr_obj, arr_obj);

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

    munit_assert_int(new_int->refcount, ==, 1);
    munit_assert_int(new_float->refcount, ==, 1);
    munit_assert_int(new_str->refcount, ==, 1);
    munit_assert_int(float_float_plus_int->refcount, ==, 1);
    munit_assert_int(float_int_plus_float->refcount, ==, 1);

    munit_assert_int(temp_vec3.x->refcount, ==, 1);
    munit_assert_int(temp_vec3.y->refcount, ==, 1);
    munit_assert_int(temp_vec3.z->refcount, ==, 1);
    // actual results can be asserted if the evaluation gives correct value

    munit_assert_null(incompatible_result1);
    munit_assert_null(incompatible_result2);
    munit_assert_null(new_arr);

    refcount_dec(int_obj);
    refcount_dec(float_obj);

    refcount_dec(str_obj);
    refcount_dec(new_int);
    refcount_dec(new_float);
    refcount_dec(new_str);
    refcount_dec(float_int_plus_float);
    refcount_dec(float_float_plus_int);
    refcount_dec(vec_obj);
    refcount_dec(arr_obj);
    refcount_dec(new_arr);

    refcount_dec(vec_a);
    refcount_dec(vec_b);
    refcount_dec(new_vec3);

    refcount_dec(incompatible_result1);
    refcount_dec(incompatible_result2);

    return MUNIT_OK;
}

static MunitTest tests[] = {
    {"/snek_object_creation", test_snek_object_creation, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL},
    {"/integer_object_creation", test_integer_obj_creation, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL},
    {"/float_object_creation", test_float_obj_creation, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL},
    {"/string_object_creation", test_string_obj_creation, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL},
    {"/array_object_creation", test_array_obj_creation, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL},
    {"/vector3_object_creation", test_vector3_obj_creation, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL},
    {"/add_snek_objects", test_snek_add, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL},
    {NULL, NULL, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL}
};

static const MunitSuite suite = {
    "/snek-tests",
    tests,
    NULL,
    1,
    MUNIT_SUITE_OPTION_NONE
};

int main(int argc, char* argv[]) {
    return munit_suite_main(&suite, NULL, argc, argv);
}
