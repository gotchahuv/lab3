#include <stdio.h>
#include <stdlib.h>
#include "stack.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <string.h>
/// добавление элемента в массив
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
void stack_free(OBJ **top)
{
    while (*top != NULL) {
        OBJ *temp = *top;
        *top = (*top)->next;
        free(temp);
    }
}
OBJ *stack_from_stream(FILE *stream)
{
    char line[1024];
    char *current;
    char *end;
    long number;
    OBJ *top = NULL;
    if (fgets(line, sizeof(line), stream) == NULL) {
        return NULL;
    }
    /* Если строка не поместилась, пропускаем её остаток */
    if (strchr(line, '\n') == NULL && !feof(stream)) {
        int ch = fgetc(stream);
        if (ch != EOF) {
            while (ch != '\n' && ch != EOF) {
                ch = fgetc(stream);
            }
            return NULL;
        }
    }
    current = line;
    while (1) {
        while (isspace((unsigned char)*current)) {
            current++;
        }
        if (*current == '\0') {
            break;
        }
        errno = 0;
        number = strtol(current, &end, 10);
        if (end == current || errno == ERANGE ||
            number < INT_MIN || number > INT_MAX) {
            stack_free(&top);
            return NULL;
        }
        if (!stack_push(&top, (int)number)) {
            stack_free(&top);
            return NULL;
        }
        current = end;
    }
    return top;
}
/// вывод стека no
void show(OBJ *top)
{
    OBJ *current = top;
    while (current != NULL) {
        printf("%d\n", current->data);
        current = current->next;
    }
}

/// удаление верхнего элемента стека
OBJ *pop(OBJ *top)
{
    if (top == NULL) {
        return top;
    }
    OBJ *ptr_next = top->next;
    free(top);
    return ptr_next;
}

/// сортировка прямым включением
OBJ *insertion_sort(OBJ *top)
{
    OBJ *sorted = NULL;
    OBJ *current;
    int temp;
    while (top != NULL) {
        current = top;
        top = top->next;
        current->next = sorted;
        sorted = current;
        while (current->next != NULL &&
               current->data > current->next->data) {
            temp = current->data;
            current->data = current->next->data;
            current->next->data = temp;
            current = current->next;
        }
    }
    return sorted;
}

/// слияние двух отсортированных частей
OBJ *merge(OBJ *left, OBJ *right)
{
    OBJ a;
    OBJ *tail = &a;
    tail->next = NULL;
    while (left != NULL && right != NULL) {
        if (left->data <= right->data) {
            tail->next = left;
            left = left->next;
        } else {
            tail->next = right;
            right = right->next;
        }
        tail = tail->next;
    }
    if (left != NULL) {
        tail->next = left;
    } else {
        tail->next = right;
    }
    return a.next;
}

/// деление стека на две части и слияние
OBJ *merge_sort(OBJ *top)
{
    if (top == NULL || top->next == NULL) {
        return top;
    }
    OBJ *slow = top;
    OBJ *fast = top->next;
    OBJ *right;
    OBJ *left;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }
    right = slow->next;
    slow->next = NULL;
    left = merge_sort(top);
    right = merge_sort(right);
    return merge(left, right);
}

/// запись отсортированного стека в файл
void write_stack_to_file(FILE *file, OBJ *top)
{
    OBJ *current = top;
    char buf[32];
    while (current != NULL) {
        if (current->next != NULL) {
            snprintf(buf, sizeof(buf), "%d ", current->data);
        } else {
            snprintf(buf, sizeof(buf), "%d\n", current->data);
        }
        fputs(buf, file);
        current = current->next;
    }
}