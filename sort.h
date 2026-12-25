#ifndef SORT_H
#define SORT_H

#include "deque.h"

void insertion_sort(Deque *ptr_deque);
void merge_sort(Deque *ptr_deque);
Optional pop_max(Deque *ptr_deque);
void rec_selection_sort(Deque *ptr_deque);
void selection_sort(Deque *ptr_deque);
void quick_sort(Deque *ptr_deque);
void bubble_sort(Deque *ptr_deque);
int sift_down(Deque *ptr_deque, int idx, int len);
void heap_sort(Deque *ptr_deque);

#endif //SORT_H