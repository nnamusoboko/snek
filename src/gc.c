#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../include/gc.h"
#include "../include/stack.h"


void mark(vm_t *vm) {
    if (vm == NULL) {
        return;
    }
    for (size_t k = 0; k < vm->frames->count; k++) {
        frame_t *frame = vm->frames->data[k];
        for (size_t j = 0; j < frame->references->count; j++) {
            snek_object_t *obj = frame->references->data[j];
            trace_mark(obj);
        }
    }
}

void trace_mark(snek_object_t *obj) {
    if (obj == NULL || obj->is_marked) {
        return;
    }
    obj->is_marked = true;

    switch (obj->kind) {
        case INTEGER:
        case FLOAT:
        case STRING:
            break;
        case ARRAY: {
            for (size_t k = 0; k < obj->data.v_array.size; k++) {
                trace_mark(obj->data.v_array.elements[k]);
            }
            break;
        }
        case VECTOR3: {
            trace_mark(obj->data.v_vector3.x);
            trace_mark(obj->data.v_vector3.y);
            trace_mark(obj->data.v_vector3.z);
            break;
        }
        default:
            assert(false);
    }
}

void sweep(vm_t *vm) {
    if (vm == NULL) {
        return;
    }

    if (vm->objects->count <= 0) {
        return;
    }

    for (size_t k = 0; k < vm->objects->count; k++) {
        snek_object_t *snek_obj = vm->objects->data[k];
        if (snek_obj->is_marked) {
            snek_obj->is_marked = false;
            continue;
        }
        free_snek_object(snek_obj);
        vm->objects->data[k] = NULL;
    }
    stack_remove_nulls(vm->objects);
}

void free_snek_object(snek_object_t *obj) {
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
     case VECTOR3: {
       break;
     }
     case ARRAY: {
       free(obj->data.v_array.elements);
       break;
     }
     }

     free(obj);
}

void garbage_collect(vm_t *vm) {
    mark(vm);
    sweep(vm);
}
