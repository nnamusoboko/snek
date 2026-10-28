#include <stdio.h>
#include <stdbool.h>
#include <assert.h>
#include "snekobject.h"

void log_object_content(snek_object_t *obj);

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

    log_object_content(int_obj);
    log_object_content(float_obj);
    log_object_content(str_obj);
    log_object_content(arr_obj);
    log_object_content(stored_obj);
    log_object_content(vec3);

    refcount_dec(int_obj);
    refcount_dec(float_obj);
    refcount_dec(str_obj);
    refcount_dec(vec3);
    refcount_dec(arr_obj);

    return 0;
}

void log_object_content(snek_object_t *obj) {
    if (obj == NULL) return;

    switch (obj->kind) {
        case INTEGER:
            printf("int: %d\n", obj->data.v_int);
            break;
        case FLOAT:
            printf("float: %f\n", obj->data.v_float);
            break;
        case STRING:
            printf("string: %s\n", obj->data.v_string);
            break;
        case ARRAY: {
            printf("---ARRAY-VALUES---\n");
            size_t size = obj->data.v_array.size;
            snek_object_t **elements = obj->data.v_array.elements;
            for(size_t k = 0; k < size; k++) {
                log_object_content(elements[k]);
            }
            printf("-------------\n");
            break;
        }
        case VECTOR3: {
            printf("---VECTOR-VALUES---\n");
            snek_vector3_t vec3 = obj->data.v_vector3;
            log_object_content(vec3.x);
            log_object_content(vec3.y);
            log_object_content(vec3.z);
            printf("------------\n");
            break;
        }
        default:
            assert(false);
    }
}
