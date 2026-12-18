#pragma once
#include "../../utils/result/def.h"
#include <stdlib.h>

#define DEFINE_LINKED_LIST_HEADER(T) \
    typedef struct T##LinkedListNode {\
        T value;\
        struct T##LinkedListNode *next;\
    } T##LinkedListNode_t; \
    \
    typedef struct { \
        T##LinkedListNode_t *head;\
        T##LinkedListNode_t *tail;\
    } T##LinkedList; \
    \
    T##LinkedList new_T##LinkedList();\
    void T##LinkedList_add(T##LinkedList *self, T value);\
    Result T##LinkedList_remove(T##LinkedList *self, T##LinkedListNode_t *item);\

#define DEFINE_LINKED_LIST(T) \
    T##LinkedList new_T##LinkedList() { \
        T##LinkedList res;\
        res.head = NULL;\
        res.tail = NULL;\
        return res;\
    }\
    \
    void delete_T##LinkedList(T##LinkedList *self, T##LinkedListNode_t *item) { \
        if (item->next == NULL) {\
            return;\
        }\
        delete_T##LinkedList(self, item->next);\
        free(item);\
    }\
    \
    void T##LinkedList_add(T##LinkedList *self, T value) { \
        T##LinkedListNode_t *new_node = malloc(sizeof(T##LinkedListNode_t));\
        new_node->value = value;\
        new_node->next = NULL;\
        \
        if (self->tail) { \
            self->tail->next = new_node;\
        } else { \
            self->tail = new_node;\
            self->head = new_node;\
        }\
    }\
    \
    Result T##LinkedList_remove(T##LinkedList *self, T##LinkedListNode_t *item) { \
        if (!item) {\
            return new_result_err(error_nullptr_argument);\
        }\
        T##LinkedListNode_t *curr = NULL;\
        T##LinkedListNode_t *prev = NULL;\
        while (curr != item || curr != NULL) {\
            prev = curr;\
            curr = self->head->next;\
        }\
        \
        if (!prev) {\
            T##LinkedListNode_t *tmp = self->head;\
            self->head = self->head->next;\
            free(tmp);\
        }\
        \
        prev->next = item->next;\
        free(curr);\
        \
        return new_result_err(error_none);\
    }\

#define LINKED_LIST(T) T##LinkedList
#define LINKED_LIST_NODE(T) T##LinkedListNode_t
#define NEW_LINKED_LIST(T) new_T##LinkedList()
#define DELETE_LINKED_LIST(T, R) delete_T##LinkedList((R), (R)->head)
#define LINKED_LIST_ADD(T, R, VAL) T##LinkedList_add((R), (VAL))
#define LINKED_LIST_REMOVE(T, R, VAL) T##LinkedList_remove((R), (VAL))
