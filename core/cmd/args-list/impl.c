#include "../../../types/string-slice/def.h"
#include "def.h"

ArgsList new_args_list() {
        ArgsList res;

        res.len = 0;
        res.size = 2;
        res.data = (StringSlice *)calloc(res.size, sizeof(*res.data));

        return res;
}

void delete_mut_args_list(ArgsList *self) { free(self->data); }

void args_list_mut_resize(ArgsList *self) {
        self->size <<= 1;
        self->data = (StringSlice *)realloc(self->data, self->size);
}

void args_list_mut_add(ArgsList *self, StringSlice slice) {
        if (self->len >= self->size) {
                (void)args_list_mut_resize(self);
        }

        self->data[self->len++] = slice;
}
