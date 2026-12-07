#ifndef CORE_APP_H
#define CORE_APP_H

#include <stdbool.h>
#include "../app/app-context/def.h"
#include "../cmd/command-list/def.h"

AppContext default_app_ctx();

void app_run(AppContext *ctx);
CommandList default_command_list();

#endif
