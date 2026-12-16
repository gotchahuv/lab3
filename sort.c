#include "stack.h"
/// сортировка прямого включения
void insertion_sort(OBJ **top)
{
    OBJ *sorted = NULL;
    int current, val;
    while (stack_pop(top, &current)){
        int moved=0;
        while (stack_pop(&sorted, &val)){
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
void merge(OBJ **result, OBJ **left, OBJ **right)
{
    OBJ *temp=NULL;
    int l_val,r_val;
    int has_l=stack_pop(left, &l_val);
    int has_r=stack_pop(right, &r_val);
    while (has_l && has_r) {
        if (l_val<=r_val) {
            stack_push(&temp,l_val);
            has_l=stack_pop(left, &l_val);
        } else {
            stack_push(&temp,r_val);
            has_r=stack_pop(right, &r_val);
        }
    }
    while (has_l){
        stack_push(&temp,l_val);
        has_l=stack_pop(left, &l_val);
    }
    while (has_r){
        stack_push(&temp, r_val);
        has_r=stack_pop(right, &r_val);
    }
    while (stack_pop(&temp,&l_val)){
        stack_push(result, l_val);
    }
}
/// cортировка стека слиянием
void merge_sort(OBJ **top)
{
    OBJ *temp=NULL;
    int val;
    int count=0;
    while (stack_pop(top,&val)){
        stack_push(&temp,val);
        count++;
    }
    if (count<=1){
        if (stack_pop(&temp,&val)){
            stack_push(top,val);
        }
        return;
    }
    int mid=count/2;
    OBJ *left=NULL;
    OBJ *right=NULL;
    for (int i=0;i< mid;i++){
        stack_pop(&temp,&val);
        stack_push(&left,val);
    }
    while (stack_pop(&temp,&val)){
        stack_push(&right,val);
    }
    merge_sort(&left);
    merge_sort(&right);
    merge(top,&left,&right);
}