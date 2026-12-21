#include <stdio.h>
#include <stdlib.h>

#include "sort.h"

int main() {
    Optional result;
    Deque *ptr_deque = init_deque();
    push_front(ptr_deque, 2);
    push_front(ptr_deque, 3);
    push_front(ptr_deque, 4);
    push_front(ptr_deque, 1);
    push_front(ptr_deque, 5);
    merge_sort(ptr_deque);
    result = pop_front(ptr_deque);
    while(result.state == 1) {
        printf("%d ", result.value);
        result = pop_front(ptr_deque);
    }

    destroy_deque(ptr_deque);
    return 0;
}