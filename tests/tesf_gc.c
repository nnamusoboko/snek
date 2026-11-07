#include "munit.h"
#include "../include/gc.h"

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

static MunitResult test_trace_mark_scalars_snek_objects(const MunitParameter params[], void *data) {
    (void)params;
    vm_t *vm = (vm_t *)data;

    snek_object_t *float_obj = new_snek_float(vm, 20.0f);
    snek_object_t *int_obj = new_snek_integer(vm, 45);
    snek_object_t *str_obj = new_snek_string(vm, "hello snek");

    munit_assert_ptr_not_null(float_obj);
    munit_assert_not_null(int_obj);
    munit_assert_not_null(str_obj);

    frame_t *frame = vm_frame_new();
    vm_frame_push(vm, frame);

    frame_reference_object(vm->frames->data[0], float_obj);
    frame_reference_object(vm->frames->data[0], int_obj);
    frame_reference_object(vm->frames->data[0], str_obj);

    mark(vm);

    munit_assert_true(float_obj->is_marked);
    munit_assert_true(str_obj->is_marked);
    munit_assert_true(int_obj->is_marked);

    return MUNIT_OK;
}

static MunitResult test_trace_mark_array(const MunitParameter params[], void *data) {
    (void)params;
    vm_t *vm = (vm_t *)data;

    snek_object_t *arr_obj1 = new_snek_array(vm, 2);
    snek_object_t *arr_obj2 = new_snek_array(vm, 1);
    set_array_value(arr_obj1, 0, new_snek_integer(vm, 20));
    set_array_value(arr_obj2, 0, new_snek_string(vm, "Hello snek"));
    set_array_value(arr_obj1, 1, arr_obj2);

    munit_assert_ptr_not_null(arr_obj1);
    munit_assert_not_null(arr_obj2);

    frame_t *frame = vm_frame_new();
    vm_frame_push(vm, frame);

    frame_reference_object(vm->frames->data[0], arr_obj1);
    frame_reference_object(vm->frames->data[0], arr_obj2);

    mark(vm);

    snek_object_t **arr = arr_obj1->data.v_array.elements;

    munit_assert_true(arr[0]->is_marked);
    munit_assert_true(arr[1]->is_marked);
    munit_assert_true(arr[1]->data.v_array.elements[0]->is_marked);

    return MUNIT_OK;
}

static MunitResult test_trace_mark_vector3(const MunitParameter params[], void *data) {
    (void)params;
    vm_t *vm = (vm_t *)data;

    snek_object_t *x = new_snek_integer(vm, 29);
    snek_object_t *vec3_a = new_snek_vector3(vm, x, x, new_snek_string(vm, "hello snek"));
    snek_object_t *vec3_b = new_snek_vector3(vm, x, x, vec3_a);

    snek_object_t *arr = new_snek_array(vm, 1);
    set_array_value(arr, 0, vec3_b);

    snek_object_t *vec3_c = new_snek_vector3(vm, x, arr, x);

    munit_assert_ptr_not_null(x);
    munit_assert_ptr_not_null(vec3_a);
    munit_assert_ptr_not_null(vec3_b);
    munit_assert_ptr_not_null(arr);
    munit_assert_ptr_not_null(vec3_c);

    frame_t *frame = vm_frame_new();
    vm_frame_push(vm, frame);

    frame_reference_object(vm->frames->data[0], x);
    frame_reference_object(vm->frames->data[0], vec3_a);
    frame_reference_object(vm->frames->data[0], vec3_b);
    frame_reference_object(vm->frames->data[0], vec3_c);

    mark(vm);

    munit_assert_true(x->is_marked);

    // marked indirectly through vec3_c
    munit_assert_true(arr->is_marked);

    munit_assert_true(vec3_a->is_marked);
    munit_assert_true(vec3_a->data.v_vector3.x->is_marked);
    munit_assert_true(vec3_a->data.v_vector3.y->is_marked);
    munit_assert_true(vec3_a->data.v_vector3.z->is_marked);

    munit_assert_true(vec3_b->is_marked);
    munit_assert_true(vec3_b->data.v_vector3.x->is_marked);
    munit_assert_true(vec3_b->data.v_vector3.y->is_marked);
    munit_assert_true(vec3_b->data.v_vector3.z->is_marked);
    munit_assert_true(vec3_b->data.v_vector3.z->data.v_vector3.x->is_marked);
    munit_assert_true(vec3_b->data.v_vector3.z->data.v_vector3.y->is_marked);
    munit_assert_true(vec3_b->data.v_vector3.z->data.v_vector3.z->is_marked);


    munit_assert_true(vec3_c->is_marked);
    munit_assert_true(vec3_c->data.v_vector3.x->is_marked);
    munit_assert_true(vec3_c->data.v_vector3.y->is_marked);
    munit_assert_true(vec3_c->data.v_vector3.y->data.v_array.elements[0]->is_marked);
    munit_assert_true(vec3_c->data.v_vector3.y->data.v_array.elements[0]->data.v_vector3.x->is_marked);
    munit_assert_true(vec3_c->data.v_vector3.y->data.v_array.elements[0]->data.v_vector3.y->is_marked);
    munit_assert_true(vec3_c->data.v_vector3.y->data.v_array.elements[0]->data.v_vector3.z->is_marked);

    munit_assert_true(vec3_c->data.v_vector3.y->data.v_array.elements[0]->data.v_vector3.z->data.v_vector3.x->is_marked);
    munit_assert_true(vec3_c->data.v_vector3.y->data.v_array.elements[0]->data.v_vector3.z->data.v_vector3.y->is_marked);
    munit_assert_true(vec3_c->data.v_vector3.y->data.v_array.elements[0]->data.v_vector3.z->data.v_vector3.z->is_marked);

    munit_assert_true(vec3_c->data.v_vector3.z->is_marked);

    return MUNIT_OK;
}

static MunitResult test_sweep(const MunitParameter params[], void *data) {
    (void)params;
    vm_t *vm = (vm_t *)data;

    snek_object_t *int_ = new_snek_integer(vm, 90);
    snek_object_t *float_ = new_snek_float(vm, 78.3f);

    munit_assert_ptr_not_null(int_);
    munit_assert_ptr_not_null(float_);

    sweep(vm);

    // local ptrs are dangling, go out of scope  on function exit, sweep helper compacts them to 0
    munit_assert_int(vm->objects->count, ==, 0);

    return MUNIT_OK;
}


static MunitResult test_garbage_collect(const MunitParameter params[], void *data) {
    (void)params;
    vm_t *vm = (vm_t *)data;

    snek_object_t *int_ = new_snek_integer(vm, 90);
    snek_object_t *float_ = new_snek_float(vm, 78.3f);
    snek_object_t *string_ = new_snek_string(vm, "hello sneklang");

    snek_object_t *arr1 = new_snek_array(vm, 2);
    snek_object_t *arr2 = new_snek_array(vm, 1);
    set_array_value(arr2, 0, float_);
    set_array_value(arr1, 0, int_);
    set_array_value(arr1, 1, arr2);

    munit_assert_ptr_not_null(int_);
    munit_assert_ptr_not_null(float_);
    munit_assert_ptr_not_null(string_);
    munit_assert_ptr_not_null(arr1);
    munit_assert_ptr_not_null(arr2);

    frame_t *frame = vm_frame_new();
    vm_frame_push(vm, frame);

    frame_reference_object(vm->frames->data[0], int_);
    frame_reference_object(vm->frames->data[0], arr1);

    mark(vm);


    munit_assert_true(int_->is_marked);
    munit_assert_true(float_->is_marked); //marked through arr1
    munit_assert_true(arr1->is_marked);
    munit_assert_true(arr2->is_marked);

    // not marked [not on any frame but tracked in vm->objects]
    munit_assert_false(string_->is_marked);

    munit_assert_int(vm->objects->count, ==, 5);

    sweep(vm);

    // These four were marked, so sweep kept them and cleared is_marked for the next cycle.
    munit_assert_ptr_not_null(int_);
    munit_assert_ptr_not_null(float_);
    munit_assert_ptr_not_null(arr1);
    munit_assert_ptr_not_null(arr2);

    munit_assert_false(int_->is_marked);
    munit_assert_false(float_->is_marked);
    munit_assert_false(arr1->is_marked);
    munit_assert_false(arr2->is_marked);

    // string_ is unmarked in vm->objects, marking doesnt change count
    munit_assert_int(vm->objects->count, ==, 4);

    return MUNIT_OK;
}

static MunitTest gc_tests[] = {
    {"/gc_mark_scalars",    test_trace_mark_scalars_snek_objects,  test_setup, test_teardown, MUNIT_TEST_OPTION_NONE, NULL},
    {"/gc_mark_array", test_trace_mark_array, test_setup, test_teardown, MUNIT_TEST_OPTION_NONE, NULL},
    {"/gc_mark_vectors",   test_trace_mark_vector3,   test_setup, test_teardown, MUNIT_TEST_OPTION_NONE, NULL},
    {"/gc_sweep",  test_sweep,  test_setup, test_teardown, MUNIT_TEST_OPTION_NONE, NULL},
    {"/gc_garbage_collect",   test_garbage_collect,   test_setup, test_teardown, MUNIT_TEST_OPTION_NONE, NULL},
    {NULL, NULL, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL}
};

const MunitSuite gc_suite = {
    "/objects_creation",
    gc_tests,
    NULL,
    1,
    MUNIT_SUITE_OPTION_NONE
};
