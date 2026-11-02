#include <stdbool.h>
#include <stdlib.h>
#include <stddef.h>
#include "mark_sweep.h"
#include "snekobject.h"
#include "stack.h"

#define  MAX_FRAMES 20
#define MAX_OBJECTS 50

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
            obj->is_marked = true; // false positive
        }
    }
}

void trace(fos_t *fos) {
    //
}
