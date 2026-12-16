#ifndef STACK_H
#define STACK_H

typedef struct tag_obj{
    int data;
    struct tag_obj* next;
}OBJ;

int stack_push(OBJ **top, int value);
OBJ *pop(OBJ *top);
void stack_free(OBJ **top);
void show(OBJ *top);
OBJ *stack_from_stream(FILE *stream);
OBJ *stack_node_create(int value);
OBJ *insertion_sort(OBJ *top);
OBJ *merge_sort(OBJ *top);
void write_stack_to_file(FILE *file,OBJ *top);
#endif