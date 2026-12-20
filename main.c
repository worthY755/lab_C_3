#include <stdio.h>
#include <stdlib.h>

#include "deque.h"

int main() {
    Optional x;
    Optional result;
    Deque *ptr_deque = init_deque();
    push_front(ptr_deque, 2);
    push_back(ptr_deque, 3);
    push_back(ptr_deque, 4);
    push_front(ptr_deque, 1);
    push_back(ptr_deque, 5);
    x = get_front(ptr_deque);
    printf("%d\n", x.state);

    result = pop_front(ptr_deque);
    while(result.state == 1) {
        printf("%d ", result.value);
        result = pop_front(ptr_deque);
    }
    destroy_deque(ptr_deque);
    return 0;
}