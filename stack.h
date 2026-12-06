#ifndef STACK_H
#define STACK_H

typedef struct tag_obj{
    int data;
    struct tag_obj* next;
}OBJ;

OBJ *push(OBJ *top, int data);
OBJ *pop(OBJ *top);
void show(OBJ *top);
OBJ *read_stack(char *line);
OBJ *insertion_sort(OBJ *top);
OBJ *merge_sort(OBJ *top);
void write_stack_to_file(FILE *file,OBJ *top);
#endif
//gcc main.c stack.c stack.c -o lab31.exe