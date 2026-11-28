#include <stdio.h>
#include <stdlib.h>
#include "stack.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <string.h>

OBJ* push(OBJ* top, int data){
    OBJ* ptr=malloc(sizeof(OBJ));
    ptr->data=data;
    ptr->next=top;
    return ptr;
}
void show(OBJ* top){
    OBJ* current=top;
    while(current!=NULL){
        printf("%d\n",current->data);
        current=current->next;
    }
}
OBJ* pop(OBJ* top){
    if(top==NULL){
        return top;
    }
    printf("Deleted: %d\n",top->data);
    OBJ* ptr_next=top->next;
    free(top);
    return ptr_next;
}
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