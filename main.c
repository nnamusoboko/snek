#include <stdio.h>
#include "snekobject.h"

int main() {
    snek_object_t *int_obj = new_snek_integer(3);
    snek_object_t *float_obj = new_snek_float(8.9);
    snek_object_t *str_obj = new_snek_string("Hello Sneklang");

    printf("int: %d\n", int_obj->data.v_int);
    printf("float: %f\n", float_obj->data.v_float);
    printf("str: %s\n", str_obj->data.v_string);

    free(int_obj);
    free(float_obj);
    free(str_obj->data.v_string);
    free(str_obj);

    return 0;
}
