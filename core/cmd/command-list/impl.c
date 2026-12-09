#include "../../../utils/error/def.h"
#include "def.h"
#include <string.h>
#include <sys/cdefs.h>

DEFINE_LIST(Command)

__attribute_warn_unused_result__
RESULT(Command) list_command_get(const CommandList *self, str name) {
    for (size_t i = 0; i < self->len; i++) {
        if (strcmp(name.data, self->data[i].name.data) == 0) {
            return RESULT_OK(Command, self->data[i]);
        }
    }

    return RESULT_ERR(Command, error_not_found);
}
