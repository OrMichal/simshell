#pragma once

#include <stdbool.h>
#include "../app/app-context/def.h"
#include "../cmd/command-list/def.h"

AppContext default_app_ctx();

void app_run(AppContext *ctx);
CommandList default_command_list();
Result execute(str *input, AppContext *ctx);
