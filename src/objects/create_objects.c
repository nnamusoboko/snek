
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>
#include "../../include/snekobject.h"
#include "../../include/vm.h"


snek_object_t *new_snek_object(vm_t *vm) {
    snek_object_t *snek_obj = calloc(1, sizeof(*snek_obj));
    if (snek_obj == NULL) {
        printf("snek object creation failed\n");
        return NULL;
    }
    snek_obj->is_marked = false;
    vm_track_object(vm, snek_obj);
    return snek_obj;
}

snek_object_t *new_snek_integer(vm_t *vm, int value) {
    snek_object_t *obj = new_snek_object(vm);
    if (obj == NULL) return NULL;
    obj->kind = INTEGER;
    obj->data.v_int = value;
    vm_track_object(vm, obj);
    return obj;
}

snek_object_t *new_snek_float(vm_t *vm, float value) {
    snek_object_t *obj = new_snek_object(vm);
    if (obj == NULL) return NULL;
    obj->kind = FLOAT;
    obj->data.v_float = value;
    vm_track_object(vm, obj);
    return obj;
}

snek_object_t *new_snek_string(vm_t *vm, char *value) {
    snek_object_t *obj = new_snek_object(vm);
    if (obj == NULL) return NULL;
    obj->kind = STRING;
    char *buf = calloc(strlen(value) + 1, sizeof(*buf));
    if (buf == NULL) {
        free(obj); //
        return NULL;
    }
    strcpy(buf, value);
    obj->data.v_string = buf;
    vm_track_object(vm, obj);

    return obj;
}

snek_object_t *new_snek_array(vm_t *vm, size_t arr_size) {
    snek_object_t *obj = new_snek_object(vm);
    if (obj == NULL) return NULL;
    snek_object_t **arr = calloc(arr_size, sizeof(snek_object_t *));
    if (arr == NULL) {
        free(obj);
        return NULL;
    };
    obj->kind = ARRAY;
    obj->data.v_array.elements = arr;
    obj->data.v_array.size = arr_size;
    vm_track_object(vm, obj);
    return obj;
}

snek_object_t *new_snek_vector3(vm_t *vm, snek_object_t *x, snek_object_t *y, snek_object_t *z) {
    if (x == NULL || y == NULL || z == NULL) return NULL;
    snek_object_t *obj = new_snek_object(vm);
   if (obj == NULL) return NULL;
   obj->kind = VECTOR3;
   obj->data.v_vector3 = (snek_vector3_t){
       .x = x,
       .y = y,
       .z = z
   };
   vm_track_object(vm, obj);
   return obj;
}

bool set_array_value(snek_object_t  *snek_obj, size_t index, snek_object_t *value) {
    if (snek_obj == NULL || value == NULL) return false;
    if (snek_obj->kind != ARRAY) {
      printf("Operation can't be done on object");
      return false;
    }

    if (index >= snek_obj->data.v_array.size) {
        printf("Index out of range\n");
        return false;
    }
    snek_object_t **arr = snek_obj->data.v_array.elements;
    arr[index] = value;
    return true;
}

snek_object_t *get_array_value(snek_object_t *snek_obj, size_t index) {
    if (snek_obj == NULL) {
        printf("NULL snek object\n");
        return NULL;
    }
    if (snek_obj->kind != ARRAY) {
        printf("Operation can't be done on object\n" );
        return NULL;
    }

    if (index >= snek_obj->data.v_array.size) {
        printf("Index out of range\n");
        return NULL;
    }

    snek_object_t *stored_obj = snek_obj->data.v_array.elements[index];
    if (stored_obj == NULL) {
        printf("No object stored at slot yet\n");
        return NULL;
    }
    return stored_obj;
}
