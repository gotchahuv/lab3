#include <stddef.h>
#include "insertion_sort.h"
void insertion_sort(OBJ **top){
    OBJ *sorted = NULL;
    int current, val;
    while (stack_pop(top, &current)==0){
        int moved=0;
        while (stack_pop(&sorted, &val)==0){
            if (val<current){
                stack_push(top,val);
                moved++;
            } else{
                stack_push(&sorted,val);
                break;
            }
        }
        stack_push(&sorted,current);
        while (moved>0){
            stack_pop(top,&val);
            stack_push(&sorted,val);
            moved--;
        }
    }
    *top=sorted;
} 