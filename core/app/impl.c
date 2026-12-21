#include "def.h"
#include "app-context/def.h"
#include "../../types/string/def.h"
#include <stdio.h>

str read_input() {
        String buff = new_empty_string();
        char c;
        while ((c = getchar()) != '\0') {
                string_mut_add(&buff, c);
        }

        str res = new_str(buff.data);
        delete_mut_string(&buff);

        return res;
}

void app_run(AppContext *ctx) {
    printf("Welcome to SIMPLE_SHELL (it's simple)\n");
    printf("\n");

    while (ctx->is_running) {
        printf("> ");
        str inp = read_input();

        printf("received: '%s'\n", inp.raw);
    }
}
