#ifndef SNEKOBJECT_H
#define SNEKOBJECT_H

#include <stddef.h>
#include <stdbool.h>

typedef struct SnekObject snek_object_t;

typedef struct SneckArray {
    size_t size;
    snek_object_t **elements;
} snek_aray_t;

typedef enum SnekObjectKind {
  INTEGER,
  FLOAT,
  STRING,
  ARRAY,
  VECTOR3
} snek_object_kind_t;

typedef struct SnekVector3 {
    snek_object_t *x, *y, *z;
} snek_vector3_t ;

typedef union SnekObjectData {
  int v_int;
  float v_float;
  char *v_string;
  snek_aray_t v_array;
  snek_vector3_t v_vector3;
} snek_object_data_t;

typedef struct SnekObject {
  snek_object_kind_t kind;
  snek_object_data_t data;

  #ifdef USE_REFCOUNT
         int refcount;
     #elif defined(USE_MARK_SWEEP)
         bool is_marked;
     #endif
} snek_object_t;

snek_object_t *new_snek_object();
snek_object_t *new_snek_integer(int value);
snek_object_t *new_snek_float(float value);
snek_object_t *new_snek_string(char *value);
snek_object_t *new_snek_array(size_t arr_size);
snek_object_t *new_snek_vector3(snek_object_t *x, snek_object_t *y, snek_object_t *z);
bool set_array_value(snek_object_t  *snek_obj, size_t index, snek_object_t *value);
snek_object_t *get_array_value(snek_object_t *snek_obj, size_t index);
void log_object_data(snek_object_t *obj);
snek_object_t *snek_add(snek_object_t *snek_obj1, snek_object_t *snek_obj2);

#endif
