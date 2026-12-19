#include "../../lexer/parsers/input/def.h"
#include "def.h"
#include "app-context/def.h"
#include <stdio.h>

Error execute(str *input, AppContext *ctx) {
        TokenList tokens;
    Error err = tokenize_input(input, &tokens);
    if (err != error_none) {
        return err;
    }

    return error_none;
}

void app_run(AppContext *ctx) {
    printf("Welcome to SIMPLE_SHELL (it's simple)\n");
    printf("\n");

    while (ctx->is_running) {
        printf("> ");
        str inp;
        Error err = read_input(&inp);
        if (err != error_none) {
            printf("An error occured during input parsing!\n");
        }
        printf("received: '%s'\n", inp.raw);
    }
}
