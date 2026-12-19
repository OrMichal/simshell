#pragma once

#include "../../../utils/generators/linked-list/def.h"

#define DEFINE_QUEUE_HEADER(T) \
        typedef struct {\
                T##LinkedList data;\
        } T##Queue;\
        T##Queue new_##T##Queue();\
        void T##Queue_enqueue(T##Queue *self, T val);\
        Error T##Queue_dequeue(T##Queue *self, T *res);\
        Error T##Queue_peek(T##Queue *self, T *res);
