#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "stack.h"
#include "stack_in_out.h"
#include "insertion_sort.h"
#include "merge_sort.h"

void clear_input(){
    char trash[128];
    while (fgets(trash, sizeof(trash), stdin) != NULL) {
        if (strchr(trash, '\n') != NULL) {
            break;
        }
    }
}
int read_choice(){
    char buf[64];
    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        return 0;
    }
    if (strchr(buf, '\n') == NULL) {
        clear_input();
        return -1;
    }
    if (buf[0] >= '0' && buf[0] <= '3' && buf[1] == '\n') {
        return strtol(buf, NULL, 10);
    }
    return -1;
}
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
int main(int argc, char *argv[]){
    FILE *file;
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    int open_result_file = 0;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--file") == 0 && i + 1 < argc && strcmp(argv[i + 1], "result.txt") == 0) {
            open_result_file = 1;
            break;
        }
    }
    if (argc > 1 && !open_result_file) {
        printf("Ошибка аргументов: после --file должен быть указан result.txt\n");
        return 1;
    }
    if (open_result_file) {
        file = fopen("result.txt", "r");
        if (file == NULL) {
            printf("Ошибка открытия файла\n");
            return 1;
        }
        char buf[1024];
        while (fgets(buf, sizeof(buf), file) != NULL) {
            fputs(buf, stdout);
        }
        if (ferror(file)) {
            printf("Ошибка чтения файла\n");
            fclose(file);
            return 1;
        }
        fclose(file);
        return 0;
    }

    while (1) {
        printf("Выберите действие:\n");
        printf("1-сортировка прямым включением\n");
        printf("2-сортировка слиянием\n");
        printf("3-график сравнения сортировок по времени работы\n");
        printf("0-выход\n");
        printf("Ваш выбор: ");
        int choice = read_choice();
        if (choice == -1) {
            printf("Ошибка ввода\n");
            continue;
        }
        if (choice == 0) {
            printf("Выход из программы\n");
            break;
        }
        if (choice == 3) {
            printf("График сравнения сортировок по времени работы\n");
            int res = system("py run_benchmark.py");
            if (res != 0) {
                printf("Ошибка при выполнении внешнего скрипта\n");
            }
            continue;
        }
        printf("Введите числа через пробел: ");
        OBJ *top = stack_from_stream(stdin);
        if (top == NULL) {
            if (feof(stdin)) {
                break;
            }
            printf("Ошибка ввода\n");
            continue;
        }
        file = fopen("result.txt", "w");
        if (file == NULL) {
            printf("Ошибка открытия файла\n");
            while (stack_pop(&top, NULL)==0) {
            }
            continue;
        }
        fputs("Неотсортированная последовательность\n", file);
        write_stack_to_file(file, &top);
        if (choice == 1) {
            insertion_sort(&top);
            fputs("Отсортированная последовательность методом прямого включения\n", file);
            write_stack_to_file(file, &top);
            printf("Отсортированная последовательность методом прямого включения\n");
            stack_to_show(&top);
        } else if (choice == 2) {
            merge_sort(&top);
            fputs("Отсортированная последовательность методом слияния\n", file);
            write_stack_to_file(file, &top);
            printf("Отсортированная последовательность методом слияния\n");
            stack_to_show(&top);
        }
        while (stack_pop(&top, NULL)==0) {
        }
        fclose(file);
    }

    return 0;
}