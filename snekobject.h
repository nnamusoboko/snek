#include <stddef.h>
#include <stdlib.h>

typedef struct SnekObject snek_object_t;

typedef struct SneckArray {
    size_t size;
    snek_object_t **elements;
} snek_aray_t;

typedef enum SnekObjectKind {
  INTEGER,
  FLOAT,
  STRING,
  ARRAY
} snek_object_kind_t;

typedef union SnekObjectData {
  int v_int;
  float v_float;
  char *v_string;
  snek_aray_t v_array;
} snek_object_data_t;

typedef struct SnekObject {
  snek_object_kind_t kind;
  snek_object_data_t data;
} snek_object_t;

snek_object_t *new_snek_integer(int value);
snek_object_t *new_snek_float(float value);
snek_object_t *new_snek_string(char *value);
snek_object_t *new_snek_array(size_t arr_size);
