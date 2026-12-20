#include <stdio.h>

#include "deque.h"

void insertion_sort(Deque *ptr_deque) {
    if (is_empty(ptr_deque)) {
        //pass
    }
    Deque temp_deque = {.back = NULL, .front = NULL};
    Optional current_value = pop_front(ptr_deque);
    Optional item;
    Optional min_value;

    push_back(&temp_deque, current_value.value);
    current_value = pop_front(ptr_deque);
    for (int current_len = 1; current_value.state; ++current_len) {
        int count_shift = 0;
        while (current_value.value >= temp_deque.front->value) {
            item = pop_front(&temp_deque);
            push_back(&temp_deque, item.value);
            ++count_shift;
        }
        push_back(&temp_deque, current_value.value);
        for (int i = 0; i < current_len - count_shift; ++i) {
            
        }
    }
}