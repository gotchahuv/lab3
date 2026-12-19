#ifndef STACK_H
#define STACK_H

typedef struct tag_obj {
    int data;
    struct tag_obj *next;
} OBJ;

int stack_push(OBJ **top, int value);
int stack_pop(OBJ **top, int *value);

#endif