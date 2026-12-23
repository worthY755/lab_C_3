#include <stdio.h>
#include <stdlib.h>

#include "sort.h"

int main() {
    Optional result;
    Deque *ptr_deque = init_deque();
    push_front(ptr_deque, 42);
    push_front(ptr_deque, 3);
    push_front(ptr_deque, 34);
    push_front(ptr_deque, 7);
    push_front(ptr_deque, 19);
    push_front(ptr_deque, 3);
    push_front(ptr_deque, 34);
    push_front(ptr_deque, 88);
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
    bubble_sort(ptr_deque);
    result = pop_front(ptr_deque);
    while(result.state) {
        printf("%d ", result.value);
        result = pop_front(ptr_deque);
    }
    destroy_deque(ptr_deque);
    return 0;
}