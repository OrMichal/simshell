#include "def.h"
#include <stdlib.h>
#include <string.h>

__attribute__((constructor))
StringSlice new_string_slice(const char *str) {
        StringSlice res;

        res.length = strlen(str);
        res.data = (char *)malloc(res.length * sizeof(*res.data));

        return res;
}

char *string_slice_get_data(const StringSlice *str) { return str->data; }
