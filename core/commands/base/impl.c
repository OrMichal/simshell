#include "def.h"
#include <stdio.h>

Error command_exit(AppContext *ctx, ArgsList *args) {
        ctx->is_running = false;

        return error_none;
}

Error command_help(AppContext *ctx, ArgsList *args) {
        printf("There is no help for you.\n");
        printf("This is a simple shell :(\n");

        return error_none;
}
