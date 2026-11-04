#include <stdio.h>
#include <stdlib.h>
#include "../../include/vm.h"
#include "../../include/constants.h"

vm_t *vm_new(void) {
    vm_t *vm = calloc(1, sizeof(*vm));
    if (vm == NULL) {
        fprintf(stderr, "Error allocating vm memory on heap\n");
        exit(1);
    }
    vm->frames = stack_new(MAX_FRAMES);
    vm->objects = stack_new(MAX_OBJECTS);
    if (vm->frames == NULL) {
        fprintf(stderr, "Error[vm_new]: stack frame creation failed\n");
        exit(1);
    }
    if (vm->objects == NULL) {
        fprintf(stderr, "Error[vm_new]: object frame creation failed\n");
        exit(1);
    }
    return vm;
}

void vm_free(vm_t *vm) {
    if (vm == NULL) {
        return;
    }

    for (size_t k = 0; k < vm->frames->count; k++) {
        vm_frame_free(vm->frames->data[k]);
    }
    stack_free(vm->frames);

    for (size_t k = 0; k < vm->objects->count; k++) {
        free_snek_object(vm->objects->data[k]);
    }
    stack_free(vm->objects);
    free(vm);
}

void vm_track_object(vm_t *vm, snek_object_t *obj) {
    if (vm == NULL) {
        return;
    }
    if (obj == NULL) {
        fprintf(stderr, "Error: null pointer to object\n");
        return;;
    }
    stack_push(vm->objects, obj);
}

frame_t *vm_frame_new(void) {
    frame_t *frame = calloc(1, sizeof(*frame));
    if (frame == NULL) {
        fprintf(stderr, "Error: failure with frame memory allocation\n");
        exit(1);
    }
    frame->references = stack_new(MAX_FRAME_OBJECTS);
    if (frame->references == NULL) {
        fprintf(stderr, "Error: failure with stack memory allocation\n");
        exit(1);
    }
    return frame;
}

void vm_frame_free(frame_t *frame) {
    if (frame == NULL) {
        return;
    }
    stack_free(frame->references);
    free(frame);
}

void vm_frame_push(vm_t *vm, frame_t *frame) {
    if (vm == NULL || frame == NULL) {
        return;
    }
    stack_push(vm->frames, frame);
}

frame_t *vm_frame_pop(vm_t *vm) {
    if (vm == NULL) {
        return NULL;
    }
    if (vm->frames->count <= 0) {
        fprintf(stderr, "Error: Empty stack\n");
        return NULL;
    }
    vm->frames->count--;
    return vm->frames->data[vm->frames->count];
}

void frame_reference_object(frame_t *frame, snek_object_t *obj) {
    if (frame == NULL) {
        return;
    }
    if (obj == NULL) {
        fprintf(stderr, "Error: null pointer to object\n");
        return;
    }
    stack_push(frame->references, obj);
}
