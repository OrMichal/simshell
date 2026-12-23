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

Error command_cd(AppContext *__ctx, ArgsList *__args) {
        if (__args->len != 1) {
                return error_invalid_syntax;
        }

        delete_str(&__ctx->PWD);
        __ctx->PWD = new_str(__args->data[0].raw);

        return error_none;
}

Error command_invalid(AppContext *__ctx, ArgsList *__args) {
        printf("invalid command!\n");

        return error_none;
}
