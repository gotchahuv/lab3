#include <stddef.h>
#include "merge_sort.h"
void merge(OBJ **result, OBJ **left, OBJ **right){
    OBJ *temp=NULL;
    int l_val,r_val;
    int has_l=(stack_pop(left, &l_val)==0);
    int has_r=(stack_pop(right, &r_val)==0);
    while (has_l && has_r) {
        if (l_val<=r_val) {
            stack_push(&temp,l_val);
            has_l=(stack_pop(left, &l_val)==0);
        } else {
            stack_push(&temp,r_val);
            has_r=(stack_pop(right, &r_val)==0);
        }
    }
    while (has_l){
        stack_push(&temp,l_val);
        has_l=(stack_pop(left, &l_val)==0);
    }
    while (has_r){
        stack_push(&temp, r_val);
        has_r=(stack_pop(right, &r_val)==0);
    }
    while (stack_pop(&temp,&l_val)==0){
        stack_push(result, l_val);
    }
}
/// cортировка стека слиянием
void merge_sort(OBJ **top){
    OBJ *left=NULL;
    OBJ *right=NULL;
    int val;
    int to_left=1;
    if ((*top)->next==NULL){
        return;
    }
    while(stack_pop(top,&val)==0){
        if(to_left){
            stack_push(&left,val);
            to_left=0;
        }else{
            stack_push(&right,val);
            to_left=1;
        }
    }
    merge_sort(&left);
    merge_sort(&right);
    merge(top, &left, &right);
}