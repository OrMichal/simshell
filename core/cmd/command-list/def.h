#pragma once

#include "../command/def.h"
#include "../args-list/def.h"
#include "../../../utils/error/def.h"

DEFINE_LIST_HEADER(Command)

Error command_list_get(const CommandList *self, str name, Command *res);
