#pragma once

#include <stdlib.h>
#include "../../types/string-slice/def.h"
#include "../../types/string-slice-array/def.h"

#define STRING_DEFAULT_SIZE 8

typedef struct {
  char *data;
  size_t len;
  size_t size;
} String;

__attribute__((constructor))
String new_string(const char *str);

__attribute__((constructor))
String new_empty_string();

void string_mut_append(String *str, const char *val);

void string_mut_add(String *str, char c);

__attribute__((visibility("hidden")))
inline void string_mut_resize(String *str);

__attribute__((destructor))
void delete_mut_string(String *str);

StringSliceList string_split(String *str, char delimiter);
