#pragma once

#include "../../../types/string-slice/def.h"
#include "../../../utils/generators/list/def.h"

typedef struct {
    str ident;
    str name;
} Operator;

DEFINE_LIST_HEADER(Operator)

Operator new_operator(str ident);
