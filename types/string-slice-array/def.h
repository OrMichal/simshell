#ifndef STRING_SLICE_LIST_H
#define STRING_SLICE_LIST_H

#include "../string-slice/def.h"

typedef struct {
  StringSlice *data;
  size_t count;
  size_t size;
} StringSliceList;

__attribute__((constructor))
StringSliceList new_string_slice_list();

void string_slice_list_add(StringSliceList *list, StringSlice value);

__attribute__((destructor))
void delete_string_slice_list(StringSliceList *list);

__attribute__((visibility("hidden")))
void string_slice_list_resize(StringSliceList *list);

#endif
