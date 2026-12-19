#include "stack_in_out.h"
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <limits.h>

/// чтение стека из потокаа
OBJ *stack_from_stream(FILE *stream)
{
    OBJ *top = NULL;
    unsigned long long number = 0;
    unsigned long long limit;
    int sign = 1;
    int in_number = 0;
    int has_digits = 0;
    int error = 0;
    int count = 0;
    int ch;
    if (stream == NULL) {
        return NULL;
    }
    while ((ch = fgetc(stream)) != '\n' && ch != EOF) {
        if (isspace((unsigned char)ch)) {
            if (in_number) {
                if (!has_digits) {
                    error = 1;
                } else {
                    int value;
                    if (sign < 0) {
                        if (number == (unsigned long long)INT_MAX + 1) {
                            value = INT_MIN;
                        } else {
                            value = -(int)number;
                        }
                    } else {
                        value = (int)number;
                    }

                    if (stack_push(&top, value) != 0) {
                        error = 1;
                    } else {
                        count++;
                    }
                }
                number = 0;
                sign = 1;
                in_number = 0;
                has_digits = 0;
            }
        } else if (ch>='0' && ch<='9') {
            in_number=1;
            has_digits=1;
            if (sign<0) {
                limit=(unsigned long long)INT_MAX + 1;
            } else {
                limit = (unsigned long long)INT_MAX;
            }

            if (number > (limit - (unsigned)(ch - '0')) / 10) {
                error = 1;
            } else if (!error) {
                number = number * 10 + (unsigned)(ch - '0');
            }
        } else if ((ch == '-' || ch == '+') && !in_number) {
            if (ch == '-') {
                sign = -1;
            } else {
                sign = 1;
            }
            in_number = 1;
        } else {
            error = 1;
        }
    }

    if (in_number) {
        if (!has_digits) {
            error = 1;
        } else {
            int value;
            if (sign < 0) {
                if (number == (unsigned long long)INT_MAX + 1) {
                    value = INT_MIN;
                } else {
                    value = -(int)number;
                }
            } else {
                value = (int)number;
            }

            if (!error && stack_push(&top, value) == 0) {
                count++;
            } else {
                error = 1;
            }
        }
    }
    if (error || count == 0) {
        while (stack_pop(&top, NULL) == 0) {
        }
        return NULL;
    }
    return top;
}
/// вывод стека
void stack_to_show(OBJ **top){
    OBJ *temp=NULL;
    int value;
    int written;
    size_t length=1;
    size_t position=0;
    char *result;
    while (stack_pop(top,&value)==0){
        written=snprintf(NULL,0,"%d\n",value);
        if (written<0){
            while (stack_pop(top,&value)==0){}
            while (stack_pop(&temp,&value)==0){}
            return;
        }
        length+=(size_t)written;
        if (stack_push(&temp,value)!=0){
            while (stack_pop(top,&value)==0){}
            while (stack_pop(&temp,&value)==0){}
            return;
        }
    }
    while(stack_pop(&temp,&value)==0){
        if (stack_push(top,value)!=0){
            while (stack_pop(top,&value)==0){}
            while (stack_pop(&temp,&value)==0){}
            printf("Ошибка выделения памяти\n");
            return;
        }
    }
    result=(char *)malloc(length* sizeof(char));
    if (result==NULL){
        while (stack_pop(&temp, &value)==0) {}
        return;
    }
    while (stack_pop(top, &value)==0) {
        written = snprintf(result + position, length - position, "%d\n", value);
        if (written < 0) {
            while (stack_pop(top, &value)==0) {}
            free(result);
            printf("Ошибка форматирования стека\n");
            return;
        }
        position += (size_t)written;
    }
    fputs(result, stdout);
    free(result);
}
/// запись стека в файл
void write_stack_to_file(FILE *file, OBJ **top) {
    if (file==NULL || top==NULL){
        return;
    }
    OBJ *temp=NULL;
    int value;
    int first=1;
    while(stack_pop(top,&value)==0){
        if(first){
            fprintf(file,"%d",value);
            first=0;
        }else {
            fprintf(file," %d",value);
        }
        if (stack_push(&temp,value)!=0){
            while(stack_pop(top,NULL)==0){}
            while(stack_pop(&temp,NULL)==0){}
            return;
            }
        }
        if (!first){
            fputc('\n',file);
        }
        while (stack_pop(&temp,&value)==0){
            if (stack_push(top,value)!=0){
                while (stack_pop(top,NULL)==0){}
                while (stack_pop(&temp,NULL)==0){}
                return;
            }
    }
}