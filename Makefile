.PHONY: all run

all: main

main.o: main.c deque.h
	gcc -c -o main.o main.c

deque_methods.o: deque_methods.c deque.h
	gcc -c -o deque_methods.o deque_methods.c

main: main.o deque_methods.o
	gcc -o main main.o deque_methods.o

run:
	./main