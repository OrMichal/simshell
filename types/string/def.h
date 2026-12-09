#pragma once

#include <stdlib.h>
#include "../../types/string-slice/def.h"
#include "../../types/string-slice-array/def.h"
#include "../../utils/error/def.h"

#define STRING_DEFAULT_SIZE 8

typedef struct {
  char *data;
  size_t len;
  size_t size;
} String;

DEFINE_RESULT_HEADER(String)

String new_string(const char *str);
String new_empty_string();
void string_mut_append(String *str, const char *val);
void string_mut_add(String *str, char c);
void string_mut_resize(String *str);
void delete_mut_string(String *str);
strList string_split(String *str, char delimiter);
