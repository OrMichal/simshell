#include "def.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>
#include "../../types/string/def.h"

str new_str(const char *val) {
    str res;

    res.length = strlen(val);
    res.data = (char *)calloc(res.length + 1, sizeof(*res.data));
    memcpy(res.data, val, res.length);
    res.data[res.length] = '\0';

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
    free(slice->data);
}

str str_to_snake_case(str *self) {
    str slice = new_str(self->data);

    for(size_t i = 0; i < self->length; i++) {
        if(isupper(self->data[i])) {
            char tmp = tolower(self->data[i]);
            slice.data[i] = '_';
            slice.data[i++] = tmp;
        }
    }

    return slice;
}
