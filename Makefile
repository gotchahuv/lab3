all: lab3.exe

lab3.exe: main.o stack.o
	gcc main.o stack.o -o lab3.exe

main.o: main.c stack.h
	gcc -c main.c -o main.o

stack.o: stack.c stack.h
	gcc -c stack.c -o stack.o

run: lab3.exe
	.\lab3.exe

clean:
	del /Q main.o stack.o lab3.exe

.PHONY: all run clean