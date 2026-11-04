#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>
#include "../../include/snekobject.h"

snek_object_t *snek_add(vm_t *vm, snek_object_t *snek_obj1, snek_object_t *snek_obj2) {
    if (snek_obj1 == NULL || snek_obj2 == NULL) {
        printf("Problem with snek objects passed\n");
        return NULL;
    }

    int obj2_kind = snek_obj2->kind;

    switch (snek_obj1->kind) {
        case INTEGER:{
            if (obj2_kind == INTEGER) {
                int sum = snek_obj1->data.v_int + snek_obj2->data.v_int;
                return new_snek_integer(vm, sum);
            }
            if (obj2_kind == FLOAT) {
               float sum = (float)snek_obj1->data.v_int + snek_obj2->data.v_float;
               return new_snek_float(vm, sum);
            }
            printf("Incompatible objects types\n");
            return NULL;
        }
        case FLOAT: {
            if (obj2_kind == FLOAT) {
                float sum = snek_obj1->data.v_float + snek_obj2->data.v_float;
                return new_snek_float(vm, sum);
            } else if (obj2_kind == INTEGER) {
               float sum = snek_obj1->data.v_float + (float)snek_obj2->data.v_int;
               return new_snek_float(vm, sum);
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
                strcat(buf, snek_obj2->data.v_string);
                snek_object_t *new_str = new_snek_string(vm, buf);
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

            snek_object_t *x = snek_add(vm, vec_a.x, vec_b.x);
            snek_object_t *y = snek_add(vm, vec_a.y, vec_b.y);
            snek_object_t *z = snek_add(vm, vec_a.z, vec_b.z);

            snek_object_t *new_vec3 = new_snek_vector3(vm, x, y, z);

            return new_vec3;
        }
        default:
            assert(false);
    }
}
