#ifndef BASE_COMMANDS_H
#define BASE_COMMANDS_H

#include "../../../core/cmd/args-list/def.h"
#include "../../../core/app/app-context/def.h"

void command_exit(AppContext *ctx, ArgsList args);
void command_help(AppContext *ctx, ArgsList args);

#endif
