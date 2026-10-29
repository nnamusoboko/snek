#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>
#include "snekobject.h"

snek_object_t *new_snek_object() {
    snek_object_t *snek_obj = calloc(1, sizeof(*snek_obj));
    if (snek_obj == NULL) {
        printf("snek object creation failed\n");
        return NULL;
    }
    snek_obj->refcount = 1;
    return snek_obj;
}

snek_object_t *new_snek_integer(int value) {
    snek_object_t *obj = new_snek_object();
    if (obj == NULL) return NULL;
    obj->kind = INTEGER;
    obj->data.v_int = value;
    return obj;
}

snek_object_t *new_snek_float(float value) {
    snek_object_t *obj = new_snek_object();
    if (obj == NULL) return NULL;
    obj->kind = FLOAT;
    obj->data.v_float = value;
    return obj;
}

snek_object_t *new_snek_string(char *value) {
    snek_object_t *obj = new_snek_object();
    if (obj == NULL) return NULL;
    obj->kind = STRING;
    char *buf = calloc(strlen(value) + 1, sizeof(*buf));
    if (buf == NULL) {
        refcount_dec(obj);
        return NULL;
    }
    strcpy(buf, value);
    obj->data.v_string = buf;
    return obj;
}

snek_object_t *new_snek_array(size_t arr_size) {
    snek_object_t *obj = new_snek_object();
    if (obj == NULL) return NULL;
    snek_object_t **arr = calloc(arr_size, sizeof(snek_object_t *));
    if (arr == NULL) {
        refcount_dec(obj);
        return NULL;
    };
    obj->kind = ARRAY;
    obj->data.v_array.elements = arr;
    obj->data.v_array.size = arr_size;
    return obj;
}

snek_object_t *new_snek_vector3(snek_object_t *x, snek_object_t *y, snek_object_t *z) {
    if (x == NULL || y == NULL || z == NULL) return NULL;
    snek_object_t *obj = new_snek_object();
   if (obj == NULL) return NULL;
   obj->kind = VECTOR3;
   obj->data.v_vector3 = (snek_vector3_t){
       .x = x,
       .y = y,
       .z = z
   };
   refcount_inc(x);
   refcount_inc(y);
   refcount_inc(z);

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
    refcount_inc(value);
    snek_object_t **arr = snek_obj->data.v_array.elements;
    if (arr[index] != NULL) {
        refcount_dec(arr[index]);
    }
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

void refcount_inc(snek_object_t *obj) {
    if (obj == NULL) {
        printf("Snek object is NULL\n");
        return;
    }
    obj->refcount++;
}

void refcount_dec(snek_object_t *obj) {
    if (obj == NULL) {
        return;
    }
    obj->refcount--;
    if (obj->refcount == 0) {
        refcount_free(obj);
    }
}

void refcount_free(snek_object_t *obj) {
    if (obj == NULL) {
        return;
    }
    switch (obj->kind) {
        case INTEGER:
        case FLOAT:
            break;
        case STRING:
            free(obj->data.v_string);
            break;
        case ARRAY: {
            size_t size = obj->data.v_array.size;
            snek_object_t **arr = obj->data.v_array.elements;
            for (size_t k = 0; k < size; k++) {
                refcount_dec(arr[k]);
            }
            free(arr);
            break;
        }
        case VECTOR3: {
            snek_vector3_t vec = obj->data.v_vector3;
            refcount_dec(vec.x);
            refcount_dec(vec.y);
            refcount_dec(vec.z);
            break;
        }
        default:
            assert(false);
    }
    free(obj);
}

void log_object_data(snek_object_t *obj) {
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
                log_object_data(elements[k]);
            }
            printf("-------------\n");
            break;
        }
        case VECTOR3: {
            printf("---VECTOR-VALUES---\n");
            snek_vector3_t vec3 = obj->data.v_vector3;
            log_object_data(vec3.x);
            log_object_data(vec3.y);
            log_object_data(vec3.z);
            printf("------------\n");
            break;
        }
        default:
            assert(false);
    }
}

snek_object_t *snek_add(snek_object_t *snek_obj1, snek_object_t *snek_obj2) {
    if (snek_obj1 == NULL || snek_obj2 == NULL) {
        printf("Problem with snek objects passed\n");
        return NULL;
    }

    int obj2_kind = snek_obj2->kind;

    switch (snek_obj1->kind) {
        case INTEGER:{
            if (obj2_kind == INTEGER) {
                int sum = snek_obj1->data.v_int + snek_obj2->data.v_int;
                return new_snek_integer(sum);
            }
            if (obj2_kind == FLOAT) {
               float sum = (float)snek_obj1->data.v_int + snek_obj2->data.v_float;
               return new_snek_float(sum);
            }
            printf("Incompatible objects types\n");
            return NULL;
        }
        case FLOAT: {
            if (obj2_kind == FLOAT) {
                float sum = snek_obj1->data.v_float + snek_obj2->data.v_float;
                return new_snek_float(sum);
            } else if (obj2_kind == INTEGER) {
               float sum = snek_obj1->data.v_float + (float)snek_obj2->data.v_float;
               return new_snek_float(sum);
            }
            printf("Incompatible object types\n");
            return NULL;
        }
        case STRING: {
            if (obj2_kind == STRING) {
                size_t target_strlen = strlen(snek_obj2->data.v_string) + strlen(snek_obj2->data.v_string) + 1;
                char *buf = calloc(target_strlen, sizeof(*buf));
                if (buf == NULL) {
                    printf("[snek_add]: Allocation for new target string on heap failed\n");
                    return NULL;
                }
                strcpy(buf, snek_obj1->data.v_string);
                strcpy(buf, snek_obj2->data.v_string);
                snek_object_t *new_str = new_snek_string(buf);
                free(buf);
                return new_str;
            }
            printf("Incompatible object types\n");
            return NULL;
        }
        case ARRAY:
            printf("To be implemented\n");
            return NULL;
        case VECTOR3: {
            if (obj2_kind != VECTOR3) {
                printf("Incompatible object types\n");
                return NULL;
            }

            snek_vector3_t vec_a = snek_obj1->data.v_vector3;
            snek_vector3_t vec_b = snek_obj2->data.v_vector3;

            snek_object_t *x = snek_add(vec_a.x, vec_b.x);
            snek_object_t *y = snek_add(vec_a.y, vec_b.y);
            snek_object_t *z = snek_add(vec_a.z, vec_b.z);

            snek_object_t *new_vec3 = new_snek_vector3(x, y, z);
            refcount_dec(x);
            refcount_dec(y);
            refcount_dec(z);

            return new_vec3;
        }
        default:
            assert(false);
    }
}
