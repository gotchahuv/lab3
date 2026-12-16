.PHONY: all run clean

all: lab3.exe

lab3.exe: main.o stack.o sort.o stack_in_out.o
	gcc main.o stack.o sort.o stack_in_out.o -o lab3.exe

main.o: main.c stack.h
	gcc -c main.c -o main.o

stack.o: stack.c stack.h
	gcc -c stack.c -o stack.o
sort.o: sort.c stack.h
	gcc -c sort.c -o sort.o
stack_in_out.o: stack_in_out.c stack.h
	gcc -c stack_in_out.c -o stack_in_out.o
run: lab3.exe
	.\lab3.exe

clean:
	del /Q main.o stack.o sort.o stack_in_out_o lab3.exe
