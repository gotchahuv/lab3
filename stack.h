#ifndef STACK_H
#define STACK_H

#include <stdio.h>

typedef struct tag_obj {
    int data;
    struct tag_obj *next;
} OBJ;

OBJ *stack_node_create(int value);
int stack_push(OBJ **top, int value);
int stack_pop(OBJ **top, int *value);
void show(OBJ *top);
OBJ *stack_from_stream(FILE *stream);
void insertion_sort(OBJ **top);
void merge(OBJ **result, OBJ **left, OBJ **right);
void merge_sort(OBJ **top);
void write_stack_to_file(FILE *file, OBJ *top);

#endif