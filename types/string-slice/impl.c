#include "def.h"
#include <stdlib.h>
#include <string.h>

const StringSlice new_string(char *str) {
        StringSlice res;

        res.length = strlen(str);
        res.data = (char *)malloc(res.length * sizeof(typeof(*res.data)));

        return res;
}

const char *get_data(const StringSlice *str) { return (const char *)str->data; }
