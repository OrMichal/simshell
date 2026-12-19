#pragma once

#include <stdlib.h>

#define DEFINE_LIST_HEADER(T) \
    typedef struct { \
        size_t len; \
        size_t size; \
        T *data; \
    } T##List; \
    \
    T##List new_##T##List(); \
    void T##List_resize(T##List *list);\
    void T##List_add(T##List *list, T val);\
    void delete_list_##T(T##List *list);\
    void delete_cleanup_list_##T(T##List *list, void (*clean)(T *val));\

#define DEFINE_LIST(T) \
    T##List new_##T##List() { \
        T##List res; \
        res.len = 0; \
        res.size = 32; \
        res.data = (T *)calloc(res.size, sizeof(T)); \
        return res; \
    }\
    \
    void T##List_resize(T##List *list) { \
        list->size <<= 1; \
        list->data = (T *)realloc(list->data, list->size * sizeof(T));\
    }\
    \
    void T##List_add(T##List *list, T val) { \
        if (list->len >= list->size) {\
            T##List_resize(list);\
        }\
        list->data[list->len++] = val;\
    }\
    \
    void delete_list_##T(T##List *list) { \
        free(list->data);\
    }\
    \
    void delete_cleanup_list_##T(T##List *list, void (*clean)(T *val)) {\
        for(size_t i = 0; i < list->len; i++) {\
            clean(&list->data[i]);\
        }\
        free(list->data);\
    }
