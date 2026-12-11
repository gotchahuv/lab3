#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "stack.h"
#include <windows.h>

void free_stack(OBJ **top){
    while (*top!=NULL){
        *top=pop(*top);
    }
}
char *read_line_dynamic(){
    size_t capacity=128;
    size_t len=0;
    char *buf=calloc(capacity,sizeof(char));
    if (buf==NULL){
        return NULL;
    }
    while (fgets(buf+len,(int)(capacity-len),stdin)!=NULL){
            len+=strlen(buf+len);
            if(len>0 && buf[len-1]=='\n'){
                return buf;
            }
            size_t new_capacity=capacity*2;
            char *new_buf=realloc(buf,new_capacity);
            if (new_buf==NULL){
                free(buf);
                return NULL;
            }
            buf=new_buf;
            capacity=new_capacity;
    }
    if (len==0){
        free(buf);
        return NULL;
    }
    return buf;
}
void clear_input(){
    char trash[128];
    while (fgets(trash,sizeof(trash),stdin)!=NULL){
        if (strchr(trash,'\n')!=NULL){
            break;
        }
    }
}
int read_choice(){
    char buf[64];
    if (fgets(buf,sizeof(buf),stdin)==NULL){
        return 0;
    }
    if (strchr(buf,'\n')==NULL){
        clear_input();
        return -1;
    }
    if (buf[0]>='0' && buf[0]<='4' && buf[1]=='\n'){
        return strtol(buf,NULL,10);
    }
    return -1;
}

int main(int argc,char *argv[]){
    FILE *file;
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    if(argc>1){
        if (argc!=3||strcmp(argv[1],"--file")!=0){
            printf("Ошибка в аргументах командной строки\n");
            exit(1);
        }
        if ((file=fopen(argv[2],"r"))==NULL){
            printf("Не удалось открыть файл\n");
            exit(2);
        }
        char buf[1024];
        while (fgets(buf,sizeof(buf),file)!=NULL){
            fputs(buf,stdout);
        }
        fclose(file);
        return 0;
    }
    while (1){
        printf("Выберите действие:\n");
        printf("1-Сортировка прямым включением\n");
        printf("2-Сортировка слиянием\n");
        printf("3-Обе сортировки\n");
        printf("4-Замер скорости сортировок на тестовых файлах\n");
        printf("0-ВЫХОД\n");
        printf("Ваш выбор: ");
        int choice=read_choice();
        if (choice==-1){
            printf("Ошибка ввода\n");
            continue;
        }
        if (choice==0){
            printf("Выход из программы\n");
            break;
        }
        if (choice==4){
            printf("Замер скорости сортировок на тестовых файлах\n");
            int res=system("py run_benchmark.py");
            if (res!=0){
                printf("Ошибка при выполнении построения графика\n");
            }
            continue;
        }
        printf("Введите числа через пробел: ");
        char *line=read_line_dynamic();
        if (line==NULL){
            if (feof(stdin)){
                break;
            }
            printf("Ошибка выделения памяти\n");
            continue;
        }
        OBJ *top=NULL;
        OBJ *top2=NULL;
        if (choice==1 || choice==3){
            top=read_stack(line);
        }
        if (choice==2 || choice==3){
            top2=read_stack(line);
        }
        if ((choice==1 && top==NULL || (choice==2 && top2==NULL) || (choice==3 && (top==NULL || top2==NULL)))){
            printf("Ошибка ввода\n");
            free(line);
            free_stack(&top);
            free_stack(&top2);
            continue;
        }
        file = fopen("result.txt", "w");
        fputs("Оригинальная последовательность\n",file);
        fputs(line,file);
        if (line[strlen(line)-1]!='\n'){
            fputc('\n',file);
        }
        free(line);
        if (choice==1 || choice==3){
            top=insertion_sort(top);
            fputs("Отсортированная последовательность методом прямого включения\n",file);
            write_stack_to_file(file,top);
            printf("Отсортированная последовательность методом прямого включения\n");
            show(top);
            free_stack(&top);
        }
        if (choice==2 || choice==3){
            top2=merge_sort(top2);
            fputs("Отсортированная последовательность методом слияния\n",file);
            write_stack_to_file(file,top2);
            printf("Отсортированная последовательность методом слияния\n");
            show(top2);
            free_stack(&top2);
        }
        fclose(file);

    }
    return 0;
}