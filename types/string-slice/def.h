#ifndef STRING_H
#define STRING_H

#include <stddef.h>

typedef struct {
  size_t length;
  char *data;
} StringSlice;

const StringSlice new_string_slice(const char *str);
const char *string_slice_get_data(const StringSlice *str);

#endif
