#ifndef GC_H
#define GC_H

#include "vm.h"
#include "snekobject.h"

void mark(vm_t *vm);
void trace_mark(snek_object_t *obj);
void sweep(vm_t *vm);
void garbage_collect(vm_t *vm);

#endif
