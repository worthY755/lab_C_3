#include <stdio.h>

#include "sort.h"

//=========================================================================================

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

//=========================================================================================

//поиск и удаление максимального элемента в очереди
Optional pop_max(Deque *ptr_deque) {
    Optional current_max = get_front(ptr_deque);
    if (current_max.state) {
        Deque *ptr_support_deque = init_deque();
        Optional support_value = pop_front(ptr_deque);

        while (support_value.state) {
            if (support_value.value > current_max.value) {
                current_max = support_value;
            }
            push_back(ptr_support_deque, support_value.value);
            support_value = pop_front(ptr_deque);
        }

        support_value = pop_front(ptr_support_deque);
        while (support_value.value != current_max.value) {
            push_back(ptr_deque, support_value.value);
            support_value = pop_front(ptr_support_deque);
        }

        support_value = pop_front(ptr_support_deque);
        while (support_value.state) {
            push_back(ptr_deque, support_value.value);
            support_value = pop_front(ptr_support_deque);
        }

        destroy_deque(ptr_support_deque);
    }
    return current_max;
}


//Рекурсивная реализация selection_sort с помощью очереди
void rec_selection_sort(Deque *ptr_deque) {
    Optional current_max = pop_max(ptr_deque);
    if (current_max.state) {
        rec_selection_sort(ptr_deque);
        push_back(ptr_deque, current_max.value);
    }
}