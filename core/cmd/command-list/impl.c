#include "../../../utils/error/def.h"
#include "def.h"
#include <string.h>
#include <sys/cdefs.h>

CommandList new_command_list() {
        CommandList res;

        res.len = 0;
        res.size = 8;
        res.data = (Command *)calloc(res.size, sizeof(*res.data));

        return res;
}

void delete_mut_command_list(CommandList *self) { free(self->data); }

void command_list_mut_resize(CommandList *self) {
        self->size <<= 1;
        self->data = (Command *)realloc(self->data, self->size);
}

void command_list_mut_add(CommandList *self, Command val) {
        if (self->len >= self->size) {
                command_list_mut_resize(self);
        }

        self->data[self->len++] = val;
}

__attribute_warn_unused_result__ Error command_list_get(const CommandList *self,
                                                        StringSlice name,
                                                        Command *res) {
        for (size_t i = 0; i < self->len; i++) {
                if (strcmp(name.data, self->data[i].name.data) == 0) {
                        *res = self->data[i];
                        return error_none;
                }
        }

        return error_not_found;
}
