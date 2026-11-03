#ifndef GC_H
#define GC_H

#include "vm.h"
#include "snekobject.h"

void mark(vm_t *vm);
void trace_mark(snek_object_t *obj);
void sweep(vm_t *vm);
void frame_push(vm_t *vm, frame_t *frame);
void garbage_collect(vm_t *vm);

#endif
