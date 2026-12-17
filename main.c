#include <stdio.h>
#include <stdlib.h>

#include "deque.h"

int main() {
    int input_value, input_index;
    elem x = {.value = 5, .next = NULL, .prev = NULL};
    elem *ptr_BegL = &x;
    elem *ptr_EndL = &x;
    while (1) {
        elem *temp_ptr = ptr_BegL;
        printf("%p\n", ptr_BegL);
        while (temp_ptr != NULL) {
            printf("%d ", temp_ptr->value);
            temp_ptr = temp_ptr->next;
        }
        printf("\n");
        scanf("%d %d", &input_value, &input_index);
        add_elem(&ptr_BegL, &ptr_EndL, input_value, input_index);
    }
    return 0;
}

/*int main() {
    int *ptr;
    int *temp_ptr;
    ptr = (int *)malloc(10 * sizeof(int));

    for (int i = 0; i < 10; ++i) {
        ptr[i] = i * i;
    }

    temp_ptr = (int *)malloc(11 * sizeof(int));

    for (int i = 0; i < 10; ++i) {
        temp_ptr[i] = ptr[i];
    }
    temp_ptr[10] = 100;

    for (int i = 0; i < 10; ++i) {
        printf("%d ", ptr[i]);
    }
    printf("\n");
    for (int i = 0; i < 11; ++i) {
        printf("%d ", temp_ptr[i]);
    }
    printf("\n");
    free(ptr);
    ptr = temp_ptr;
    for (int i = 0; i < 11; ++i) {
        printf("%d ", ptr[i]);
    }
    free(ptr);
    return 0;
}*/