#ifndef SNEKOBJECT_H
#define SNEKOBJECT_H

#include <stddef.h>
#include <stdbool.h>

typedef struct SnekObject snek_object_t;
typedef struct VirtualMachine vm_t;

typedef struct SnekArray {
    size_t size;
    snek_object_t **elements;
} snek_array_t;

typedef enum SnekObjectKind {
    INTEGER,
    FLOAT,
    STRING,
    ARRAY,
    VECTOR3
} snek_object_kind_t;

typedef struct SnekVector3 {
    snek_object_t *x;
    snek_object_t *y;
    snek_object_t *z;
} snek_vector3_t;

typedef union SnekObjectData {
    int v_int;
    float v_float;
    char *v_string;
    snek_array_t v_array;
    snek_vector3_t v_vector3;
} snek_object_data_t;

typedef struct SnekObject {
    snek_object_kind_t kind;
    snek_object_data_t data;
    bool is_marked;
} snek_object_t;

snek_object_t *new_snek_object(vm_t *vm);
snek_object_t *new_snek_integer(vm_t *vm, int value);
snek_object_t *new_snek_float(vm_t *vm, float value);
snek_object_t *new_snek_string(vm_t *vm, char *value);
snek_object_t *new_snek_array(vm_t *vm, size_t arr_size);
snek_object_t *new_snek_vector3(vm_t *vm, snek_object_t *x, snek_object_t *y, snek_object_t *z);

bool set_array_value(snek_object_t *snek_obj, size_t index, snek_object_t *value);
snek_object_t *get_array_value(snek_object_t *snek_obj, size_t index);
snek_object_t *snek_add(vm_t *vm, snek_object_t *snek_obj1, snek_object_t *snek_obj2);

void free_snek_object(snek_object_t *obj);
void log_object_data(snek_object_t *obj);

#endif
