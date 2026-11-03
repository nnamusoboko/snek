#ifndef VM_H
#define VM_H

#include "stack.h"
#include "snekobject.h"

typedef struct VirtualMachine {
    stack_t *frames;
    stack_t *objects;
} vm_t;

typedef struct StackFrame {
    stack_t *references; // Local roots for current scope
} frame_t;

vm_t *vm_new(void);
void vm_free(vm_t *vm);

void vm_track_object(vm_t *vm, snek_object_t *obj);

frame_t *vm_frame_new(void);
void vm_frame_free(frame_t *frame);
void vm_frame_push(vm_t *vm, frame_t *frame);
frame_t *vm_frame_pop(vm_t *vm);
void frame_reference_object(frame_t *frame, snek_object_t *obj);

#endif
