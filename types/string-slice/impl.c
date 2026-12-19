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
    String buff = new_empty_string();
    va_list args;
    va_start(args, first);

    const char *curr = first;
    while (curr != NULL) {
        string_mut_append(&buff, curr);
        curr = va_arg(args, const char *);
    }

    str res = new_str(buff.data);
    delete_mut_string(&buff);

    va_end(args);
    return res;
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

strList str_split(str *__slice, char delim) {
    String buff = new_empty_string();
    strList res = new_strList();

    for (size_t i = 0; i < __slice->length; i++) {
        if (__slice->raw[i] != delim) {
            string_mut_add(&buff, __slice->raw[i]);
        } else {
            strList_add(&res, new_str(buff.data));
            delete_mut_string(&buff);
            buff = new_empty_string();
        }
    }
    strList_add(&res, new_str(buff.data));
    delete_mut_string(&buff);

    return res;
}
