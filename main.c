#include <stdio.h>
#include "snekobject.h"

int main() {
    snek_object_t *int_obj = new_snek_integer(3);
    snek_object_t *float_obj = new_snek_float(8.9);
    snek_object_t *str_obj = new_snek_string("Hello Sneklang");

    snek_object_t *arr_obj = new_snek_array(5);
    set_array_value(arr_obj, 2, int_obj);
    set_array_value(arr_obj, 0, new_snek_string("Snek snek"));

    printf("int: %d\n", int_obj->data.v_int);
    printf("float: %f\n", float_obj->data.v_float);
    printf("str: %s\n", str_obj->data.v_string);
    printf("arr-element at index 2: %d\n", arr_obj->data.v_array.elements[2]->data.v_int);
    printf("arr-element at index 0: %s\n", arr_obj->data.v_array.elements[0]->data.v_string);

    // free(int_obj);
    free(float_obj);
    free(str_obj->data.v_string);
    free(str_obj);

    for (size_t k = 0; k < arr_obj->data.v_array.size; k++) {
        if (arr_obj->data.v_array.elements[k] != NULL) {
            if (arr_obj->data.v_array.elements[k]->kind == STRING) {
                free(arr_obj->data.v_array.elements[k]->data.v_string);
            }
            free(arr_obj->data.v_array.elements[k]);
        }
    }
    free(arr_obj->data.v_array.elements);
    free(arr_obj);

    return 0;
}
