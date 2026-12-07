#pragma once

#include <stddef.h>

typedef struct {
  size_t length;
  char *data;
} StringSlice;

__attribute__((constructor))
StringSlice new_string_slice(const char *str);
char *string_slice_get_data(const StringSlice *str);
