#include <stdio.h>
#include "snekobject.h"

int main() {
    snek_object_t *int_obj = new_snek_integer(3);
    snek_object_t *float_obj = new_snek_float(8.9);
    snek_object_t *str_obj = new_snek_string("Hello Sneklang");

    snek_object_t *arr_obj = new_snek_array(5);
    set_array_value(arr_obj, 2, int_obj);
    set_array_value(arr_obj, 0, new_snek_string("Snek snek"));
    snek_object_t *stored_obj = get_array_value(arr_obj, 3);

    snek_object_t *vec3 = new_snek_vector3(int_obj, float_obj, str_obj);

    // increment reference count for stack references to objects
    refcount_inc(int_obj);
    refcount_inc(float_obj);
    refcount_inc(str_obj);
    refcount_inc(stored_obj);
    refcount_inc(vec3);

    printf("int: %d\n", int_obj->data.v_int);
    printf("float: %f\n", float_obj->data.v_float);
    printf("str: %s\n", str_obj->data.v_string);
    printf("arr-element at index 2: %d\n", arr_obj->data.v_array.elements[2]->data.v_int);
    printf("arr-element at index 0: %s\n", arr_obj->data.v_array.elements[0]->data.v_string);
    printf("vec3.x.v_int: %d\n", vec3->data.v_vector3.x->data.v_int);
    if (get_array_value(arr_obj, 3) != NULL) {
        switch (stored_obj->kind) {
            case INTEGER:
                printf("stored int: %d\n", str_obj->data.v_int);
                break;
            case FLOAT:
                printf("stored int: %f\n", str_obj->data.v_float);
                break;
            case STRING:
                printf("stored int: %s\n", str_obj->data.v_string);
                break;
            case ARRAY:
                printf("Array object stored\n");
                break;
            case VECTOR3:
                printf("Vector3 object stored\n");
                break;
            default:
                printf("unknown stored object");
        }
    }


    refcount_dec(int_obj);
    refcount_dec(float_obj);
    refcount_dec(str_obj);
    refcount_dec(vec3);
    refcount_dec(arr_obj);

    return 0;
}
