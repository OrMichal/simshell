#include "../string-slice/def.h"
#include "def.h"
#include <stdlib.h>

__attribute__((constructor)) StringSliceList new_string_slice_list() {
        StringSliceList list;

        list.count = 0;
        list.size = 8;
        list.data = (StringSlice *)calloc(list.size, sizeof(StringSlice));

        return list;
}

__attribute__((destructor)) void
delete_string_slice_list(StringSliceList *list) {
        free(list->data);
}

__attribute__((visibility("hidden"))) void
string_slice_list_resize(StringSliceList *list) {
        list->size <<= 1;
        list->data = (StringSlice *)realloc(list->data,
                                            list->size * sizeof(StringSlice));
}

void string_slice_list_add(StringSliceList *list, StringSlice value) {
        if (list->count >= list->size) {
                string_slice_list_resize(list);
        }

        list->data[list->count++] = value;
}
