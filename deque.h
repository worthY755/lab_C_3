#ifndef DEQUE_H
#define DEQUE_H

#include "optional.h"

//=========================================================================================

typedef struct Deque Deque;

//=========================================================================================
//функции
Deque *init_deque(void);
void destroy_deque(Deque *ptr_deque);
int is_empty(Deque *ptr_deque);
Optional get_front(Deque *ptr_deque);
Optional get_back(Deque *ptr_deque);
void push_front(Deque *ptr_deque, int value);
void push_back(Deque *ptr_deque, int value);
Optional pop_front(Deque *ptr_deque);
Optional pop_back(Deque *ptr_deque);
int len_deque(Deque *ptr_deque);
void print_deque(Deque *ptr_deque);

#endif // DEQUE_H