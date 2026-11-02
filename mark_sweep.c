#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "mark_sweep.h"
#include "stack.h"

#define  MAX_FRAMES 100
#define MAX_OBJECTS 500
#define MAX_FRAME_OBJECTS 50

fos_t *new_fos(void) {
    fos_t *fos = calloc(1, sizeof(*fos));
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

frame_t *new_frame(fos_t *fos) {
    if (fos == NULL) {
        return NULL;
    }
    frame_t *frame = calloc(1, sizeof(*frame));
    if (frame == NULL) {
        printf("frame memory allocation has failed\n");
        return NULL;
    }
    frame->references = stack_new(MAX_FRAME_OBJECTS);
    frame_push(fos, frame);
    return frame;
}

void frame_push(fos_t *fos, frame_t *frame) {
    if (fos == NULL || frame == NULL) {
        return;
    }
    stack_push(fos->frames, frame);
}

frame_t *frame_pop(fos_t *fos) {
    if (fos->frames->count == 0) {
        return NULL;
    }
    return stack_pop(fos->frames);
}

void mark(fos_t *fos) {
    if (fos == NULL) {
        return;
    }
    for (size_t k = 0; k < fos->frames->count; k++) {
        frame_t *frame = fos->frames->data[k];
        for (size_t j = 0; j < frame->references->count; j++) {
            snek_object_t *obj = frame->references->data[j];
            trace_mark(obj);
        }
    }
}

void trace_mark(snek_object_t *obj) {
    if (obj == NULL) {
        return;
    }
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
        case VECTOR3:
        default:
            assert(false);
    }
    if (!obj->is_marked) {
        obj->is_marked = true;
    }
}

// void trace(fos_t *fos) {

// }
