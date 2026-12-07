#include "def.h"
#include "../../types/string-slice/def.h"
#include "../string-slice-array/def.h"
#include <stdlib.h>
#include <string.h>

__attribute__((visibility("hidden")))
inline void string_mut_resize(String *str) {
        str->size <<= 1;
        str->data = (char *)realloc(str->data, str->size);
}

__attribute__((always_inline, visibility("hidden")))
inline size_t max(size_t __lhs, size_t __rhs) {
    return __lhs > __rhs ? __lhs : __rhs;
}

__attribute__((constructor))
String new_string(const char *str) {
        String res;
        size_t n = strlen(str);

        res.len = n;
        res.size = max(n, STRING_DEFAULT_SIZE) + 1;
        res.data = (char *)calloc(res.size, sizeof(char));
        (void)memcpy(res.data, str, n);

        return res;
}

__attribute((constructor))
String new_empty_string() {
        String res;

        res.len = 0;
        res.size = STRING_DEFAULT_SIZE + 1;
        res.data = (char *)calloc(STRING_DEFAULT_SIZE, sizeof(char));
        (void)memcpy(res.data, "", 1);

        return res;
}

__attribute__((destructor))
void delete_mut_string(String *str) {
        free(str->data);
}

void string_mut_append(String *str, const char *val) {
        const size_t n = strlen(val);

        if (str->len + n >= str->size) {
                string_mut_resize(str);
        }

        (void)memcpy(str->data + str->len, val, n);
        str->len += n;
}

void string_mut_add(String *str, char c) {
        if (str->len >= str->size) {
                string_mut_resize(str);
        }

        str->data[str->len++] = c;

        if (str->len >= str->size) {
                string_mut_resize(str);
        }

        str->data[str->len] = '\0';
}

StringSliceList string_split(String *str, char delimiter) {
        StringSliceList slices = new_string_slice_list();

        String buffer = new_empty_string();
        for (size_t i = 0; i < str->len; i++) {
                if (str->data[i] == delimiter) {
                        string_slice_list_add(&slices,
                                              new_string_slice(buffer.data));
                        continue;
                }

                string_mut_add(&buffer, str->data[i]);
        }

        if (strcmp(buffer.data, "") != 0) {
                string_slice_list_add(&slices, new_string_slice(buffer.data));
        }

        return slices;
}
