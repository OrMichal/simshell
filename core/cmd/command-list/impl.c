#include "../../../utils/error/def.h"
#include "def.h"
#include <string.h>
#include <sys/cdefs.h>

DEFINE_LIST(Command)

__attribute_warn_unused_result__
Error list_command_get(const CommandList *self, str name, Command *res) {
    for (size_t i = 0; i < self->len; i++) {
        if (strcmp(name.raw, self->data[i].name.raw) == 0) {
                *res = self->data[i];
                return error_none;
        }
    }

    return error_not_found;
}
