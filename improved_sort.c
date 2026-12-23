#include "sort.h"
#include <stdio.h>

//=========================================================================================

//алгоритм слияния двух стеков, сложность O(n)
void merge(Deque *ptr_deque, Deque *ptr_first_deque, Deque *ptr_second_deque) {
    print_deque(ptr_first_deque);
    printf("| ");
    print_deque(ptr_second_deque);
    printf(" -> ");

    Deque *ptr_support_deque = init_deque();
    Optional first_value = pop_front(ptr_first_deque);
    Optional second_value = pop_front(ptr_second_deque);

    while (first_value.state && second_value.state) {
        if (first_value.value < second_value.value) {
            push_front(ptr_support_deque, first_value.value);
            first_value = pop_front(ptr_first_deque);
        } else {
            push_front(ptr_support_deque, second_value.value);
            second_value = pop_front(ptr_second_deque);
        }
    }

    while (first_value.state) {
        push_front(ptr_support_deque, first_value.value);
        first_value = pop_front(ptr_first_deque);
    }

    while (second_value.state) {
        push_front(ptr_support_deque, second_value.value);
        second_value = pop_front(ptr_second_deque);
    }

    Optional support_value = pop_front(ptr_support_deque);
    while (support_value.state) {
        push_front(ptr_deque, support_value.value);
        support_value = pop_front(ptr_support_deque);
    }

    print_deque(ptr_deque);
    printf("\n");

    destroy_deque(ptr_support_deque);
}

//реализация mergesort с помощью стека
void merge_sort(Deque *ptr_deque) {
    print_deque(ptr_deque);
    printf("\n");
    int len = len_deque(ptr_deque);
    if (len >= 2) {
        Optional support_value;
        Deque *ptr_support_deque = init_deque();
        Deque *ptr_first_deque = init_deque();
        Deque *ptr_second_deque = init_deque();

        support_value = pop_front(ptr_deque);
        while (support_value.state) {
            push_front(ptr_support_deque, support_value.value);
            support_value = pop_front(ptr_deque);
        }

        for (int i = 0; i < (len / 2); ++i) {
            support_value = pop_front(ptr_support_deque);
            push_front(ptr_first_deque, support_value.value);
        }
        for (int i = 0; i < len - (len / 2); ++i) {
            support_value = pop_front(ptr_support_deque);
            push_front(ptr_second_deque, support_value.value);
        }

        merge_sort(ptr_first_deque);
        merge_sort(ptr_second_deque);

        merge(ptr_deque, ptr_first_deque, ptr_second_deque);

        destroy_deque(ptr_first_deque);
        destroy_deque(ptr_second_deque);
        destroy_deque(ptr_support_deque);
    }
}

//=========================================================================================

//Реализация quick_sort с помощью очереди
void quick_sort(Deque *ptr_deque) {
    int len = len_deque(ptr_deque);
    if (len >= 2) {
        Optional pivot = pop_front(ptr_deque);
        Deque *ptr_left_deque = init_deque();
        Deque *ptr_right_deque = init_deque();
        Optional support_value = pop_front(ptr_deque);

        while (support_value.state) {
            if (support_value.value <= pivot.value) {
                push_back(ptr_left_deque, support_value.value);
            } else {
                push_back(ptr_right_deque, support_value.value);
            }
            support_value = pop_front(ptr_deque);
        }

        quick_sort(ptr_left_deque);
        quick_sort(ptr_right_deque);

        support_value = pop_front(ptr_left_deque);
        while (support_value.state) {
            push_back(ptr_deque, support_value.value);
            support_value = pop_front(ptr_left_deque);
        }

        push_back(ptr_deque, pivot.value);

        support_value = pop_front(ptr_right_deque);
        while (support_value.state) {
            push_back(ptr_deque, support_value.value);
            support_value = pop_front(ptr_right_deque);
        }

        destroy_deque(ptr_left_deque);
        destroy_deque(ptr_right_deque);
    }
}

//=========================================================================================