#include <stdio.h>
#include <stdlib.h>

#include "sort.h"

int main() {
    Optional result;
    Deque *ptr_deque = init_deque();
    push_back(ptr_deque, 50);
    push_back(ptr_deque, 5);
    push_back(ptr_deque, 40);
    push_back(ptr_deque, 10);
    push_back(ptr_deque, 25);
    push_back(ptr_deque, 35);
    push_back(ptr_deque, 20);
    push_back(ptr_deque, 2);
    push_back(ptr_deque, 8);
    push_back(ptr_deque, 15);
    push_back(ptr_deque, 22);
    push_back(ptr_deque, 33);
    push_back(ptr_deque, 37);
    push_back(ptr_deque, 12);
    push_back(ptr_deque, 18);
    push_front(ptr_deque, 15);
    push_front(ptr_deque, 61);
    push_front(ptr_deque, 24);
    push_front(ptr_deque, 9);
    push_front(ptr_deque, 15);
    push_front(ptr_deque, 73);
    push_front(ptr_deque, 56);
    push_front(ptr_deque, 11);
    push_front(ptr_deque, 95);
    push_front(ptr_deque, 3);
    push_front(ptr_deque, 15);
    push_front(ptr_deque, 34);
    push_front(ptr_deque, 68);
    print_deque(ptr_deque);
    printf("\n");
    heap_sort(ptr_deque);
    print_deque(ptr_deque);
    printf("\n");
    print_deque(ptr_deque);
    destroy_deque(ptr_deque);
    return 0;
}