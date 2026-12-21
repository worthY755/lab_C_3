.PHONY: all run

all: main

main.o: main.c sort.h
	gcc -c -o main.o main.c

deque_methods.o: deque_methods.c deque.h
	gcc -c -o deque_methods.o deque_methods.c

simple_sort.o: simple_sort.c sort.h
	gcc -c -o simple_sort.o simple_sort.c

improved_sort.o: improved_sort.c sort.h
	gcc -c -o improved_sort.o improved_sort.c

main: main.o deque_methods.o simple_sort.o improved_sort.o
	gcc -o main main.o deque_methods.o simple_sort.o improved_sort.o

run:
	./main