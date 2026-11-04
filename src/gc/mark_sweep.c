#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../../include/gc.h"
#include "../../include/constants.h"


vm_t *new_fos(void) {
    vm_t *fos = calloc(1, sizeof(*fos));
    if (fos == NULL) {
        return NULL;
    }
    fos->frames = stack_new(MAX_FRAMES);
    fos->objects = stack_new(MAX_OBJECTS);
    if (fos->frames == NULL || fos->objects == NULL) {
        free(fos);
        exit(1);
    }

    return fos;
}

frame_t *new_frame(vm_t *vm) {
    if (vm == NULL) {
        return NULL;
    }
    frame_t *frame = calloc(1, sizeof(*frame));
    if (frame == NULL) {
        printf("frame memory allocation has failed\n");
        return NULL;
    }
    frame->references = stack_new(MAX_FRAME_OBJECTS);
    frame_push(vm, frame);
    return frame;
}

void frame_push(vm_t *vm, frame_t *frame) {
    if (vm == NULL || frame == NULL) {
        return;
    }
    stack_push(vm->frames, frame);
}

frame_t *frame_pop(vm_t *vm) {
    if (vm->frames->count == 0) {
        return NULL;
    }
    return stack_pop(vm->frames);
}

void frame_reference_object(frame_t *frame, snek_object_t *obj) {
  stack_push(frame->references, obj);
}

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
