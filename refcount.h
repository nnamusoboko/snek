#ifndef REFCOUNT_H
#define REFCOUNT_H

#include "snekobject.h"

void refcount_inc(snek_object_t *obj);
void refcount_dec(snek_object_t *obj);
void refcount_free(snek_object_t *obj);

#endif
