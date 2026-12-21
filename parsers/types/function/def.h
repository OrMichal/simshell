#pragma once
#include "../../../types/string-slice/def.h"

typedef struct {
        str name;
        strList args;
} Function_t;

Function_t function_from_str(str *__str);
void delete_function(Function_t *self);
strList parse_function_brackets(str *__str);
