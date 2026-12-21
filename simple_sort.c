#include <stdio.h>

#include "sort.h"

//реализация insertion_sort с помощью стека
void insertion_sort(Deque *ptr_deque) {
    Deque *ptr_sorted_deque = init_deque();
    Deque *ptr_temp_deque = init_deque();
    Optional current_value;
    Optional support_value;

    current_value = pop_front(ptr_deque);
    while (current_value.state) {
        support_value = get_front(ptr_sorted_deque);
        while (support_value.state && support_value.value > current_value.value) {
            support_value = pop_front(ptr_sorted_deque);
            push_front(ptr_temp_deque, support_value.value);
            support_value = get_front(ptr_sorted_deque);
        }

        push_front(ptr_sorted_deque, current_value.value);

        support_value = pop_front(ptr_temp_deque);
        while (support_value.state) {
            push_front(ptr_sorted_deque, support_value.value);
            support_value = pop_front(ptr_temp_deque);
        }

        current_value = pop_front(ptr_deque);
    }

    support_value = pop_front(ptr_sorted_deque);
    while (support_value.state) {
        push_front(ptr_deque, support_value.value);
        support_value = pop_front(ptr_sorted_deque);
    }

    destroy_deque(ptr_sorted_deque);
    destroy_deque(ptr_temp_deque);
}