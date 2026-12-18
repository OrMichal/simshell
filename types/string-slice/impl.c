#include "def.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>
#include "../../types/string/def.h"

str new_str(const char *val) {
    str res;

    res.length = strlen(val);
    res.raw = (char *)calloc(res.length + 1, sizeof(*res.raw));
    memcpy(res.raw, val, res.length);
    res.raw[res.length] = '\0';

    return res;
}

str new_str_varg(const char *first, ...) {
    String str = new_empty_string();
    va_list args;
    va_start(args, first);

    const char *curr = first;
    while (curr != NULL) {
        string_mut_append(&str, curr);
        curr = va_arg(args, const char *);
    }

    return new_str(str.data);
}

void delete_str(str *slice) {
    free(slice->raw);
}

str str_to_snake_case(str *self) {
    str slice = new_str(self->raw);

    for(size_t i = 0; i < self->length; i++) {
        if(isupper(self->raw[i])) {
            char tmp = tolower(self->raw[i]);
            slice.raw[i] = '_';
            slice.raw[i++] = tmp;
        }
    }

    return slice;
}

bool str_eq(str *__lhs, str *__rhs) {
    return strcmp(__lhs->raw, __rhs->raw) == 0;
}

LIST(str) str_split(str *__slice, char delim) {
    String buff = new_empty_string();
    LIST(str) res = NEW_LIST(str);

    for (size_t i = 0; i < __slice->length; i++) {
        if (__slice->raw[i] != delim) {
            string_mut_add(&buff, __slice->raw[i]);
        } else {
            LIST_ADD(str, &res, new_str(buff.data));
            buff = new_empty_string();
        }
    }

    return res;
}
