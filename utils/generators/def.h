#pragma once
#include <stdlib.h>

#define DEFINE_LIST_HEADER(T) \
    typedef struct { \
        size_t len; \
        size_t size; \
        T *data; \
    } T##List; \
    \
    T##List new_list_##T(); \
    void list_##T##_resize(T##List *list);\
    void list_##T##_add(T##List *list, T val);\
    void delete_list_##T(T##List *list);\
    void delete_cleanup_list_##T(T##List *list, void (*clean)(T *val));\

#define DEFINE_LIST(T) \
    T##List new_list_##T() { \
        T##List res; \
        res.len = 0; \
        res.size = 32; \
        res.data = (T *)calloc(res.size, sizeof(T)); \
        return res; \
    }\
    \
    void list_##T##_resize(T##List *list) { \
        list->size <<= 1; \
        list->data = (T *)realloc(list->data, list->size * sizeof(T));\
    }\
    \
    void list_##T##_add(T##List *list, T val) { \
        if (list->len >= list->size) {\
            list_##T##_resize(list);\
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
    }\

#define LIST(T) T##List

#define NEW_LIST(T) new_list_##T()
#define LIST_ADD(T, R, VAL) list_##T##_add(R, (VAL))

#define LIST_DELETE(T, R) delete_list_##T(R)
#define LIST_CLEANUP_DELETE(T, R, F) delete_cleanup_list_##T(R, F)

#define DEFINE_RESULT_HEADER(T) \
    typedef struct { \
        Error err;\
        T data;\
    } Result##T;\
    \
    Result##T new_result_##T##_ok(T data);\
    Result##T new_result_##T##_err(Error err);

#define DEFINE_RESULT(T) \
    RESULT(T) new_result_##T##_ok(T data) { \
        RESULT(T) res;\
        res.err = error_none;\
        res.data = data; \
        return res; \
    }\
    RESULT(T) new_result_##T##_err(Error err) { \
        RESULT(T) res;\
        res.err = err;\
        return res; \
    }\
