#pragma once

#include "../../utils/error/def.h"
#include "../../utils/generators/def.h"
#include <stdbool.h>


typedef struct {
  size_t length;
  char *raw;
} str;


#include "../../utils/result/def.h"

DEFINE_RESULT_HEADER(str)
DEFINE_LIST_HEADER(str)

str new_str(const char *str);
void delete_str(str *slice);
str new_str_varg(const char *fmt, ...);
bool str_eq(str *__lhs, str *__rhs);
