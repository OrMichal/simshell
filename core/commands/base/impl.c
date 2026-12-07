#include "def.h"
#include <stdio.h>

void command_exit(AppContext *ctx, ArgsList args) { ctx->is_running = true; }

void command_help(AppContext *ctx, ArgsList args) {
        printf("There is no help for you.\n");
        printf("This is a simple shell :(\n");
}
