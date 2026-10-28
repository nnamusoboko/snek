#include "snekobject.h"


int main() {
    snek_object_t *int_obj = new_snek_integer(3);
    snek_object_t *float_obj = new_snek_float(8.9);
    snek_object_t *str_obj = new_snek_string("Hello Sneklang");

    snek_object_t *arr_obj = new_snek_array(5);
    snek_object_t *arr2 = new_snek_array(3);
    set_array_value(arr_obj, 2, int_obj);
    set_array_value(arr2, 0, float_obj);
    set_array_value(arr2, 1, int_obj);
    set_array_value(arr2, 2, str_obj);
    set_array_value(arr_obj, 2, arr2);
    snek_object_t *stored_obj = get_array_value(arr_obj, 3);

    snek_object_t *vec3 = new_snek_vector3(int_obj, float_obj, str_obj);

    log_object_data(int_obj);
    log_object_data(float_obj);
    log_object_data(str_obj);
    log_object_data(arr_obj);
    log_object_data(stored_obj);
    log_object_data(vec3);

    refcount_dec(int_obj);
    refcount_dec(float_obj);
    refcount_dec(str_obj);
    refcount_dec(vec3);
    refcount_dec(arr_obj);
    refcount_dec(stored_obj);
    refcount_dec(arr2);

    return 0;
}
