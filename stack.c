#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

/// создание узла стека
OBJ *stack_node_create(int value)
{
    OBJ *new_node = malloc(sizeof(OBJ));
    if (new_node == NULL) {
        return NULL;
    }
    new_node->data = value;
    new_node->next = NULL;
    return new_node;
}
/// добавление элемента на вершину стека
int stack_push(OBJ **top, int value)
{
    OBJ *node = stack_node_create(value);
    if (node == NULL) {
        return 0;
    }
    node->next = *top;
    *top = node;
    return 1;
}
/// извлечение значения верхнего элемента стека
int stack_pop(OBJ **top, int *value)
{
    if (top == NULL || *top == NULL) {
        return 0;
    }
    OBJ *temp = *top;
    if (value != NULL) {
        *value = temp->data;
    }
    *top = temp->next;
    free(temp);
    return 1;
}
