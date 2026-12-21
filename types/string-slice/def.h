#pragma once

#include "../../utils/error/def.h"
#include "../../utils/generators/list/def.h"
#include <stdbool.h>
#include <stdlib.h>

typedef struct {
  size_t length;
  char *raw;
} str;

DEFINE_LIST_HEADER(str)

str new_str(const char *str);
void delete_str(str *slice);

/*
 * Creates a new string slice using variadic params.
 * Last parameter must be NULL!
 */
str new_str_varg(const char *fmt, ...);
bool str_eq(str *__lhs, str *__rhs);
strList str_split(str *__slice, char delim);
bool str_contains(str *__str, char c);
bool str_contains_chars(str *__str, char __chars[]);
