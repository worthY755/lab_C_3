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

/*
//меняем ноды с указанныйми индексами местами, если значение в левой ноде меньше значения в правой
int step_of_sift(Deque *ptr_deque, int idx, int len) {
    if (left_idx < 0  || left_idx >= len || right_idx < 0 || right_idx >= len) {
        return 0;
    } else if (left_idx == right_idx) {
        return 0;
    }
    if (left_idx > right_idx) {
        left_idx += right_idx;
        right_idx = left_idx - right_idx;
        left_idx -= right_idx;
    }
    Optional support_value;
    for (int i = 0; i < left_idx; ++i) {
        support_value = pop_front(ptr_deque);
        push_back(ptr_deque, support_value.value);
    }

    Optional left_value = pop_front(ptr_deque);

    for (int i = 0; i < right_idx - left_idx - 1; ++i) {
        support_value = pop_front(ptr_deque);
        push_back(ptr_deque, support_value.value);
    }

    Optional right_value = pop_front(ptr_deque);

    Optional min_value = (left_value.value > right_value.value) ? right_value : left_value;
    Optional max_value = (left_value.value > right_value.value) ? left_value : right_value;

    push_front(ptr_deque, min_value.value);

    for (int i = 0; i < right_idx - left_idx - 1; ++i) {
        support_value = pop_back(ptr_deque);
        push_front(ptr_deque, support_value.value);
    }
    
    push_front(ptr_deque, max_value.value);

    for (int i = 0; i < left_idx; ++i) {
        support_value = pop_back(ptr_deque);
        push_front(ptr_deque, support_value.value);
    }

    return 1;
}*/

int sift_down(Deque *ptr_deque, int idx, int len) {
    if (idx < 0 || idx >= len) {
        return 0;
    }

    //спуск до idx
    int current_idx = 0;
    Optional support_value;
    
    for (; current_idx < idx; ++current_idx) {
        support_value = pop_front(ptr_deque);
        push_back(ptr_deque, support_value.value);
    }

    //просеивание пока не дойдем до конца или пока parent не станет больше child
    Deque *ptr_stack_local_max = init_deque();
    int parent_idx = idx;
    int end_of_sift = 0;
    Optional parent = pop_front(ptr_deque);
    ++current_idx;

    while ((parent_idx * 2 + 2) < len && end_of_sift == 0) {
        for (; current_idx < parent_idx * 2 + 1; ++current_idx) {
            support_value = pop_front(ptr_deque);
            push_back(ptr_deque, support_value.value);
        }

        Optional left_child = pop_front(ptr_deque);
        ++current_idx;
        Optional right_child = pop_front(ptr_deque);
        ++current_idx;

        if (left_child.value > right_child.value) {
            if (parent.value >= left_child.value) {
                push_back(ptr_deque, left_child.value);
                push_back(ptr_deque, right_child.value);
                end_of_sift = 1;
            } else {
                push_front(ptr_stack_local_max, left_child.value);
                push_back(ptr_deque, right_child.value);
                parent_idx = parent_idx * 2 + 1;
            }
        } else {
            if (parent.value >= right_child.value) {
                push_back(ptr_deque, left_child.value);
                push_back(ptr_deque, right_child.value);
                end_of_sift = 1;
            } else {
                push_front(ptr_stack_local_max, right_child.value);
                push_back(ptr_deque, left_child.value);
                parent_idx = parent_idx * 2 + 2;
            }
        }

    }

    //проверяем крайний случай, когда у parent один child
    if ((parent_idx * 2 + 2) == len && end_of_sift == 0) {
        for (; current_idx < parent_idx * 2 + 1; ++current_idx) {
            support_value = pop_front(ptr_deque);
            push_back(ptr_deque, support_value.value);
        }

        Optional left_child = pop_front(ptr_deque);
        ++current_idx;

        if (parent.value >= left_child.value) {
            push_back(ptr_deque, left_child.value);
        } else {
            push_front(ptr_stack_local_max, left_child.value);
            parent_idx = parent_idx * 2 + 1;
        }
    }

    //последним элементом добавляется исходный parent
    push_front(ptr_stack_local_max, parent.value);

    //возвращаем все элементы и вставляем максимумы из stack_local_max
    for (; current_idx > 0; --current_idx) {
        if (current_idx == parent_idx + 1 && is_empty(ptr_stack_local_max) == 0) {
            support_value = pop_front(ptr_stack_local_max);
            push_front(ptr_deque, support_value.value);
            parent_idx = (parent_idx - 1) / 2;
        } else {
            support_value = pop_back(ptr_deque);
            push_front(ptr_deque, support_value.value);
        }
    }

    destroy_deque(ptr_stack_local_max);
    return 1;
}


//Реализация heap_sort с помощью дека
void heap_sort(Deque *ptr_deque) {
    int len = len_deque(ptr_deque);

    //Первая фаза: Построение первичной кучи
    for (int i = len / 2 -1; i >= 0; --i) {
        sift_down(ptr_deque, i, len);
    }

    //Вторая фаза: забираем вершину, вставляем вместо неё последнюю ноду и делаем sift_down
    Deque *ptr_sorted_deque = init_deque();
    Optional support_value;

    for (; len > 1; --len) {
        support_value = pop_front(ptr_deque);
        push_front(ptr_sorted_deque, support_value.value);
        support_value = pop_back(ptr_deque);
        push_front(ptr_deque, support_value.value);
        sift_down(ptr_deque, 0, len - 1);
    }

    support_value = pop_front(ptr_sorted_deque);
    while (support_value.state) {
        push_back(ptr_deque, support_value.value);
        support_value = pop_front(ptr_sorted_deque);
    }

    destroy_deque(ptr_sorted_deque);
}