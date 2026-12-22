#include <stdio.h>
#include <stdlib.h>

#include "deque.h"

//=========================================================================================

typedef struct Node {
    int value;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct Deque{
    Node *front;
    Node *back;
} Deque;

//=========================================================================================

Deque *init_deque(void) {
    Deque *ptr_deque = (Deque *)malloc(sizeof(Deque));
    ptr_deque->back = NULL;
    ptr_deque->front = NULL;
    return ptr_deque;
}

void destroy_deque(Deque *ptr_deque) {
    Optional result;
    do {
        result = pop_front(ptr_deque);
    } while (result.state);
    free(ptr_deque);
}

//=========================================================================================

int is_empty(Deque *ptr_deque) {
    if (ptr_deque->front == NULL) {
        return 1;
    }
    return 0;
}

//=========================================================================================

Optional get_front(Deque *ptr_deque) {
    Optional result = {.state = 0};
    if (is_empty(ptr_deque) == 0) {
        result.value = ptr_deque->front->value;
        result.state = 1;
    }
    return result;
}

Optional get_back(Deque *ptr_deque) {
    Optional result = {.state = 0};
    if (is_empty(ptr_deque) == 0) {
        result.value = ptr_deque->back->value;
        result.state = 1;
    }
    return result;
}

//=========================================================================================

void push_front(Deque *ptr_deque, int value) {
    Node *temp_ptr;
    temp_ptr = (Node *)malloc(sizeof(Node));
    temp_ptr->value = value;
    temp_ptr->next = ptr_deque->front;
    temp_ptr->prev = NULL;
    if (is_empty(ptr_deque) == 0) {
        (ptr_deque->front)->prev = temp_ptr;
    } else {
        ptr_deque->back = temp_ptr;
    }
    ptr_deque->front = temp_ptr;
}

void push_back(Deque *ptr_deque, int value) {
    Node *temp_ptr;
    temp_ptr = (Node *)malloc(sizeof(Node));
    temp_ptr->value = value;
    temp_ptr->prev = ptr_deque->back;
    temp_ptr->next = NULL;
    if (is_empty(ptr_deque) == 0) {
        (ptr_deque->back)->next = temp_ptr;
    } else {
        ptr_deque->front = temp_ptr;
    }
    ptr_deque->back = temp_ptr;
}

//=========================================================================================

Optional pop_front(Deque *ptr_deque) {
    Node *temp_ptr;
    Optional result = {.state = 1};
    if (is_empty(ptr_deque)) {
        result.state = 0;
        return result;
    }
    result.value = (ptr_deque->front)->value;
    temp_ptr = ptr_deque->front;
    ptr_deque->front = temp_ptr->next;
    free(temp_ptr);
    if (ptr_deque->front == NULL) {
        ptr_deque->back = NULL;  
    } else {
        (ptr_deque->front)->prev = NULL;
    }
    return result;
}

Optional pop_back(Deque *ptr_deque) {
    Node *temp_ptr;
    Optional result = {.state = 1};
    if (is_empty(ptr_deque)) {
        result.state = 0;
        return result;
    }
    result.value = (ptr_deque->back)->value;
    temp_ptr = ptr_deque->back;
    ptr_deque->back = temp_ptr->prev;
    free(temp_ptr);
    if (ptr_deque->back == NULL) {
        ptr_deque->front = NULL;
    } else {
        (ptr_deque->back)->next = NULL;
    }
    return result;
}

//=========================================================================================

int len_deque(Deque *ptr_deque) {
    int count_nodes = 0;
    Deque *ptr_temp_deque = init_deque();
    Optional current_value = pop_front(ptr_deque);
    while (current_value.state) {
        push_front(ptr_temp_deque, current_value.value);
        current_value = pop_front(ptr_deque);
        ++count_nodes;
    }
    current_value = pop_front(ptr_temp_deque);
    while (current_value.state) {
        push_front(ptr_deque, current_value.value);
        current_value = pop_front(ptr_temp_deque);
    }
    destroy_deque(ptr_temp_deque);
    return count_nodes;
}

//=========================================================================================

void print_deque(Deque *ptr_deque) {
    Deque *ptr_support_deque = init_deque();
    Optional current_value = pop_front(ptr_deque);
    while (current_value.state) {
        printf("%d ", current_value.value);
        push_front(ptr_support_deque, current_value.value);
        current_value = pop_front(ptr_deque);
    }
    current_value = pop_front(ptr_support_deque);
    while (current_value.state) {
        push_front(ptr_deque, current_value.value);
        current_value = pop_front(ptr_support_deque);
    }
    destroy_deque(ptr_support_deque);
}

//=========================================================================================

/*int add_Node(deque *ptr_deque, int value, int index) {
    Node *temp_ptr;
    Node *ptr_new_Node = (Node *)malloc(sizeof(Node));
    ptr_new_Node->value = value;

    if (index >= 0) {
        temp_ptr = *(ptr_ptr_BegL);
        for (int i = 0; i < index; ++i) {
            if (temp_ptr == NULL) {
                printf("Выход за пределы списка, значение %d не было добавлено", value);
                return 1;
            }
            temp_ptr = temp_ptr->next;
        }
        ptr_new_Node->next = temp_ptr;
        if (temp_ptr == NULL) {
            ptr_new_Node->prev = *ptr_ptr_EndL;
            (*ptr_ptr_EndL)->next = ptr_new_Node;
            *(ptr_ptr_EndL) = ptr_new_Node;
        } else {
            ptr_new_Node->prev = temp_ptr->prev;
            (ptr_new_Node->prev)->next = ptr_new_Node;
            if (index == 0) {
                *(ptr_ptr_BegL) = ptr_new_Node;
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
        ptr_new_Node->prev = temp_ptr->prev;
        if (temp_ptr == NULL) {
            ptr_new_Node->next = *(ptr_ptr_BegL);
            *(ptr_ptr_BegL) = ptr_new_Node;
        } else {
            ptr_new_Node->next = temp_ptr;
        }
    } //добавление элемента с конца

    return 0;
} //add_Node()*/