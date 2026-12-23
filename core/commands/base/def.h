#pragma once

#include "../../../core/cmd/args-list/def.h"
#include "../../../core/app/app-context/def.h"

Error command_exit(AppContext *ctx, ArgsList *args);
Error command_help(AppContext *ctx, ArgsList *args);
Error command_cd(AppContext *__ctx, ArgsList *args);
Error command_invalid(AppContext *__ctx, ArgsList *args);
