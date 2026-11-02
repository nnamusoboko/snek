#ifndef MARK_SWEEP_H
#define MARK_SWEEP_H

#include "snekobject.h"
#include "stack.h"

typedef struct FramesObjectsStore {
  stack_t *frames;
  stack_t *objects;
} fos_t;

typedef struct StackFrame {
  stack_t *references;
} frame_t;

fos_t *new_fos(void);
void free_fos(fos_t *fos);
frame_t *frame_pop(fos_t *fos);
void frame_push(fos_t *fos, frame_t *frame);
void mark(fos_t *fos);
void trace_mark(snek_object_t *obj);
void sweep(fos_t *fos);

#endif
