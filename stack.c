#include <stdio.h>
#include <stdlib.h>
#include "stack.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <string.h>
/// добавление элемента в массив
OBJ* push(OBJ* top, int data){
    OBJ* ptr=calloc(sizeof(OBJ),1);
    ptr->data=data;
    ptr->next=top;
    return ptr;
}
/// вывод стека
void show(OBJ* top){
    OBJ* current=top;
    while(current!=NULL){
        printf("%d\n",current->data);
        current=current->next;
    }
}
/// удаление элемента из массива
OBJ* pop(OBJ* top){
    if(top==NULL){
        return top;
    }
    OBJ* ptr_next=top->next;
    free(top);
    return ptr_next;
}
///чтение стека 
OBJ *read_stack(char *line){
    OBJ *top=NULL;
    char *current=line;
    char *end;
    long number;
    while(*current!='\0'){
        while (isspace(*current)){
            current++;
        }
        if (*current=='\0'){
            break;
        }
        errno=0;
        number=strtol(current,&end,10);
        if (end == current || errno == ERANGE ||
            number<INT_MIN||number>INT_MAX) {
            while (top != NULL) {
                top = pop(top);
            }
            return NULL;
        }
        top = push(top, (int)number);
        current = end;
    }
    return top;
}
///сортировка прямым включением
OBJ *insertion_sort(OBJ *top)
{
    OBJ *sorted=NULL;
    OBJ *current;
    int temp;
    while (top!=NULL) {
        current=top;
        top=top->next;
        current->next=sorted;
        sorted=current;
        while (current->next!=NULL &&
            current->data>current->next->data) {
            temp=current->data;
            current->data=current->next->data;
            current->next->data=temp;
            current=current->next;
        }
    }
    return sorted;
}
///сортировка методом слияния
OBJ *merge(OBJ *left,OBJ *right){
    OBJ a;
    OBJ *tail=&a;
    tail->next=NULL;
    while (left!=NULL && right!=NULL){
        if (left->data<=right->data){
            tail->next=left;
            left=left->next;
    }else{
        tail->next=right;
        right=right->next;
    }
    tail=tail->next;
}
    if (left!=NULL){
        tail->next=left;
    }else{
        tail->next=right;
    }
    return a.next;
}
///деление массива на две части и слияние
OBJ *merge_sort(OBJ *top){
    if (top==NULL ||top->next==NULL){
        return top;
    }
    OBJ *slow=top;
    OBJ *fast=top->next;
    OBJ *right;
    OBJ *left;
    while (fast!=NULL && fast->next!=NULL){
        slow=slow->next;
        fast=fast->next->next;
    }
    right=slow->next;
    slow->next=NULL;
    left=merge_sort(top);
    right=merge_sort(right);
    return merge(left,right);

}
///ЗАПИСЬ ОСОРТИРОВАННОГО СТЕКА В ФАЙЛ
void write_stack_to_file(FILE *file,OBJ *top){
    OBJ *current=top;
    char buf[32];
    while (current!=NULL){
        if (current->next!=NULL){
            snprintf(buf,sizeof(buf),"%d ",current->data);
        }else{
            snprintf(buf,sizeof(buf),"%d\n",current->data);
        }
        fputs(buf,file);
        current=current->next;
    }
}