#include "../../types/string/def.h"
#include "../../lexer/persers/input/def.h"
#include "def.h"
#include "app-context/def.h"
#include <stdio.h>

Result execute(str *input, AppContext *ctx) {
    RESULT(TokenList) res = tokenize_input(input);
    if (res.err != error_none) {
        return new_result_err(res.err);
    }

    return new_result_err(error_none);
}

void app_run(AppContext *ctx) {
    String input = new_empty_string();
    printf("Welcome to SIMPLE_SHELL (it's simple)\n");
    printf("\n");

    while (ctx->is_running) {
        printf("> ");
        RESULT(str) inp = read_input();
        if (inp.err != error_none) {
            printf("An error occured during input parsing!\n");
        }
        printf("received: '%s'\n", input.data);
    }
}
