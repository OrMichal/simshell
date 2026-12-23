#include "def.h"
#include "../../types/string-slice/def.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>

DEFINE_LIST(str)

void string_mut_resize(String *str) {
    size_t new_size = str->size << 1;
    char *new_data = realloc(str->data, (new_size + 1) * sizeof(char));

    if (!new_data) {
        exit(2);
    }

    str->data = new_data;
    str->size = new_size;
}

String new_string(const char *str) {
    String res;
    size_t n = strlen(str);

    res.len = n;
    res.size = (n + 1) > STRING_DEFAULT_SIZE ? (n + 1) : STRING_DEFAULT_SIZE;

    res.data = (char *)calloc(res.size, sizeof(char));
    memcpy(res.data, str, n + 1);

    return res;
}

String new_empty_string() {
    String res;

    res.len = 0;
    res.size = STRING_DEFAULT_SIZE + 1;
    res.data = calloc(res.size, sizeof(char));
    res.data[0] = '\0';

    return res;
}

void delete_mut_string(String *str) {
    free(str->data);
}

void string_mut_append(String *str, const char *val) {
    const size_t n = strlen(val);

    while (str->len + n >= str->size) {
        string_mut_resize(str);
    }

    memcpy(str->data + str->len, val, n);
    str->len += n;
    str->data[str->len] = '\0';
}

void string_mut_add(String *str, char c) {
    if (str->len + 1 >= str->size) {
        string_mut_resize(str);
    }

    str->data[str->len++] = c;
    str->data[str->len] = '\0';
}

strList string_split(String *str, char delimiter) {
    strList slices = new_strList();

    String buffer = new_empty_string();
    for (size_t i = 0; i < str->len; i++) {
        if (str->data[i] == delimiter) {
            string_mut_append(&buffer, new_str(buffer.data).raw);
            continue;
        }

        string_mut_add(&buffer, str->data[i]);
    }

    if (strcmp(buffer.data, "") != 0) {
        strList_add(&slices, new_str(buffer.data));
    }

    return slices;
}

void string_delete_whitespaces(String *self) {
        bool brack = false;
        String buff = new_empty_string();

        for (size_t i = 0; i < self->len; i++) {
                if (self->data[i] == '\"') {
                        brack = !brack;
                        string_mut_add(&buff, '"');
                        continue;
                }

                if (!brack && isspace(self->data[i])) {
                        continue;
                }

                string_mut_add(&buff, self->data[i]);
        }

        delete_mut_string(self);
        *self = buff;
}
