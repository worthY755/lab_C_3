#include <stdio.h>
#include <stdlib.h>

#include "deque.h"

int add_elem(elem **ptr_ptr_BegL, elem **ptr_ptr_EndL, int value, int index) {
    elem *temp_ptr;
    elem *ptr_new_elem = (elem *)malloc(sizeof(elem));
    ptr_new_elem->value = value;

    if (index >= 0) {
        temp_ptr = *(ptr_ptr_BegL);
        for (int i = 0; i < index; ++i) {
            if (temp_ptr == NULL) {
                printf("Выход за пределы списка, значение %d не было добавлено", value);
                return 1;
            }
            temp_ptr = temp_ptr->next;
        }
        ptr_new_elem->next = temp_ptr;
        if (temp_ptr == NULL) {
            ptr_new_elem->prev = *ptr_ptr_EndL;
            (*ptr_ptr_EndL)->next = ptr_new_elem;
            *(ptr_ptr_EndL) = ptr_new_elem;
        } else {
            ptr_new_elem->prev = temp_ptr->prev;
            (ptr_new_elem->prev)->next = ptr_new_elem;
            if (index == 0) {
                *(ptr_ptr_BegL) = ptr_new_elem;
            }
        }

    } //добавление элемента с начала

    else {
        temp_ptr = *(ptr_ptr_EndL);
        for (int i = -1; i > index; --i) {
            if (temp_ptr == NULL) {
                printf("Выход за пределы массива, значение %d не было добавлено", value);
            }
            temp_ptr = temp_ptr->prev;
        }
        ptr_new_elem->prev = temp_ptr->prev;
        if (temp_ptr == NULL) {
            ptr_new_elem->next = *(ptr_ptr_BegL);
            *(ptr_ptr_BegL) = ptr_new_elem;
        } else {
            ptr_new_elem->next = temp_ptr;
        }
    } //добавление элемента с конца

    return 0;
} //add_elem()
