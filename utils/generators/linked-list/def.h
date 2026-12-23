#pragma once
#include "../../../utils/error/def.h"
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
    T##LinkedList new_##T##LinkedList();\
    void T##LinkedList_add(T##LinkedList *self, T value);\
    Error T##LinkedList_remove(T##LinkedList *self, T##LinkedListNode_t *item);\
    void delete_##T##LinkedList(T##LinkedList *self);\
    void delete_##T##LinkedListNodes(T##LinkedList *self, T##LinkedListNode_t *item);

#define DEFINE_LINKED_LIST(T) \
    T##LinkedList new_##T##LinkedList() { \
        T##LinkedList res;\
        res.head = NULL;\
        res.tail = NULL;\
        return res;\
    }\
    \
    void delete_##T##LinkedListNodes(T##LinkedList *self, T##LinkedListNode_t *item) { \
        if (!item->next || !self) {\
            return;\
        }\
        delete_##T##LinkedListNodes(self, item->next);\
        free(item);\
    }\
    void delete_##T##LinkedList(T##LinkedList *self) {\
        if (!self) return;\
        delete_##T##LinkedListNodes(self, self->head);\
        free(self->tail);\
    }\
    void delete_cleanup_##T##LinkedList(T##LinkedList *self, void (*clean_up)(T *)) {\
        if (!self) return;\
        delete_##T##LinkedListNodes(self, self->head);\
        clean_up(&self->tail->value);\
        free(self->tail);\
    }\
    \
    void T##LinkedList_add(T##LinkedList *self, T value) { \
        T##LinkedListNode_t *new_node = malloc(sizeof(T##LinkedListNode_t));\
        new_node->value = value;\
        new_node->next = NULL;\
        \
        if (self->tail) { \
            self->tail->next = new_node;\
            self->tail = new_node;\
        } else { \
            self->tail = new_node;\
            self->head = new_node;\
        }\
    }\
    \
        [[nodiscard]]\
        Error T##LinkedList_remove(T##LinkedList *self, T##LinkedListNode_t *item) { \
                if (!self || !item) {\
                        return error_nullptr_argument;\
                }\
                \
                T##LinkedListNode_t *curr = self->head;\
                T##LinkedListNode_t *prev = NULL;\
                \
                while (curr && curr != item) {\
                        prev = curr;\
                        curr = curr->next;\
                }\
                \
                if (self->tail == item) {\
                        self->tail = prev;\
                }\
                if (!curr) {\
                        return error_not_found;\
                }\
                if (!prev) {\
                        self->head = curr->next;\
                } else {\
                        prev->next = curr->next;\
                }\
                free(curr);\
                return error_none;\
        }\
        [[nodiscard]]\
        Error T##LinkedList_cleanup_remove(T##LinkedList *self, T##LinkedListNode_t *item, void (*cleanup_fn)(T *val)) { \
                if (!self || !item) {\
                        return error_nullptr_argument;\
                }\
                \
                T##LinkedListNode_t *curr = self->head;\
                T##LinkedListNode_t *prev = NULL;\
                \
                while (curr && curr != item) {\
                        prev = curr;\
                        curr = curr->next;\
                }\
                \
                if (self->tail == item) {\
                        self->tail = prev;\
                }\
                if (!curr) {\
                        return error_not_found;\
                }\
                if (!prev) {\
                        self->head = curr->next;\
                } else {\
                        prev->next = curr->next;\
                }\
                cleanup_fn(&curr->value);\
                free(curr);\
                return error_none;\
        }\
