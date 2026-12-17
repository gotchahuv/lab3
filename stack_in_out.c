#include "stack.h"
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <string.h>

/// чтение стека из потокаа
OBJ *stack_from_stream(FILE *stream){
    char line[1024];
    char *current;
    char *end;
    long number;
    OBJ *top = NULL;
    if (fgets(line, sizeof(line), stream) == NULL) {
        return NULL;
    }
    ///Если строка не поместилась, пропускаем её остаток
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
            while (stack_pop(&top, NULL)){
            }
            return NULL;
        }
        if (!stack_push(&top, (int)number)) {
            while (stack_pop(&top, NULL)){
            }
            return NULL;
        }
        current = end;
    }
    return top;
}
/// вывод стека
void show(OBJ *top){
    OBJ *current = top;
    while (current != NULL) {
        printf("%d\n", current->data);
        current = current->next;
    }
}
/// запись стека в файл
void write_stack_to_file(FILE *file, OBJ *top){
    OBJ *current = top;
    char buf[13];///2147483648(intmax/intmin)+/n+/0==13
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