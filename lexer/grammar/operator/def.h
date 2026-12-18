#pragma once

#include "../../../types/string-slice/def.h"

typedef struct {
    str ident;
    str name;
} Operator;

DEFINE_RESULT_HEADER(Operator)
DEFINE_LIST_HEADER(Operator)

Operator new_operator(str ident);
