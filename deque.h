#ifndef DEQUE_H
#define DEQUE_H

//=========================================================================================

typedef struct elem {
    int value;
    struct elem *prev;
    struct elem *next;
} elem;

//=========================================================================================
//функции
int add_elem(elem **ptr_ptr_BegL, elem **ptr_ptr_EndL, int value, int index);

#endif //DEQUE_H