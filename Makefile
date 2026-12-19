.PHONY: all run clean

all:lab3.exe
lab3.exe: main.o stack.o stack_in_out.o insertion_sort.o merge_sort.o
	gcc main.o stack.o stack_in_out.o insertion_sort.o merge_sort.o -o lab3.exe
main.o: main.c stack.h stack_in_out.h insertion_sort.h merge_sort.h
	gcc -c main.c -o main.o
stack.o: stack.c stack.h
	gcc -c stack.c -o stack.o
stack_in_out.o: stack_in_out.c stack_in_out.h stack.h
	gcc -c stack_in_out.c -o stack_in_out.o
insertion_sort.o: insertion_sort.c insertion_sort.h stack.h
	gcc -c insertion_sort.c -o insertion_sort.o
merge_sort.o: merge_sort.c merge_sort.h stack.h
	gcc -c merge_sort.c -o merge_sort.o
run: lab3.exe
	.\lab3.exe