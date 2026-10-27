#include <stdlib.h>
#include <string.h>
#include "snekobject.h"

snek_object_t *new_snek_integer(int value) {
    snek_object_t *obj = calloc(1, sizeof(*obj));
    if (obj == NULL) return NULL;
    obj->kind = INTEGER;
    obj->data.v_int = value;
    return obj;
}

snek_object_t *new_snek_float(float value) {
    snek_object_t *obj = calloc(1, sizeof(*obj));
    if (obj == NULL) return NULL;
    obj->kind = FLOAT;
    obj->data.v_float = value;
    return obj;
}

snek_object_t *new_snek_string(char *value) {
    snek_object_t *obj = calloc(1, sizeof(*obj));
    if (obj == NULL) return NULL;
    obj->kind = STRING;
    char *buf = calloc(strlen(value) + 1, sizeof(*buf));
    if (buf == NULL) {
        free(obj);
        return NULL;
    }
    strcpy(buf, value);
    obj->data.v_string = buf;
    return obj;
}

snek_object_t *new_snek_array(size_t arr_size) {
    snek_object_t *obj = calloc(1, sizeof(*obj));
    if (obj == NULL) return NULL;
    snek_object_t **arr = calloc(arr_size, sizeof(snek_object_t *));
    if (arr == NULL) {
        free(obj);
        return NULL;
    };
    obj->kind = ARRAY;
    obj->data.v_array.elements = arr;
    obj->data.v_array.size = arr_size;
    return obj;
}

snek_object_t *new_snek_vector3(snek_object_t *x, snek_object_t *y, snek_object_t *z) {
    if (x == NULL || y == NULL || z == NULL) return NULL;
    snek_object_t *obj = calloc(1, sizeof(*obj));
   if (obj == NULL) return NULL;
   obj->kind = VECTOR3;
   obj->data.v_vector3 = (snek_vector3_t){
       .x = x,
       .y = y,
       .z = z
   };
   return obj;
}
