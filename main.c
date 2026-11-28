#include <stdio.h>
#include "stack.h"

int main(){
    char line[1024];
    OBJ *top=NULL;
    FILE *file;
    printf("Enter mass");
    if(fgets(line,sizeof(line),stdin)==NULL){
        return 1;
    }
    top=read_stack(line);
    if(top==NULL){
        printf("Invalid input");
        return 1;
    }
    file=fopen("result.txt","w");
    if (file==NULL){
        perror("result.txt");
        while(top!=NULL){
            top=pop(top);
        }
        return 1;
    }
    fputs(line,file);
    fclose(file);
    printf("Show stack\n");
    show(top);
    top=insertion_sort(top);
    show(top);
    while (top!=NULL){
        top=pop(top);
    }
    return 0;
}
