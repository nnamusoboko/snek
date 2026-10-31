#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

stack_t *stack_new(size_t capacity) {
    if (capacity == 0) {
        return NULL;
    }
    stack_t *stack = calloc(1, sizeof(*stack));
    if (stack == NULL) {
        return NULL;
    }
    stack->data = calloc(capacity, sizeof(void *));
    if (stack->data == NULL) {
        free(stack);
        return NULL;
    }
    stack->capacity = capacity;
    stack->count = 0;
    return stack;
}

void stack_push(stack_t *stack, void *obj) {
    if (stack == NULL || obj == NULL) {
        return;
    }

    if (stack->count == stack->capacity) {
        stack->capacity = 2 * stack->capacity;
        stack->data = realloc(stack->data, stack->capacity * sizeof(*(stack->data)));
        if (stack->data == NULL) {
            printf("reallocation failed\n");
            exit(1);
        }
    }

    stack->data[stack->count] = obj;
    stack->count++;
}

void *stack_pop(stack_t *stack) {
    if (stack == NULL) {
        return NULL;
    }
    if (stack->count == 0) {
        //empty
        return NULL;
    }
    stack->count--;
    return stack->data[stack->count];
}

void stack_free(stack_t *stack) {
    if (stack == NULL) {
        //todo[better message]
        return;
    }
    if (stack->data != NULL) {
        free(stack->data);
    }
    free(stack);
}
