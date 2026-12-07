#include "../../types/string/def.h"
#include "../commands/base/def.h"
#include "def.h"
#include <stdio.h>

void read_input(String *inp, AppContext *ctx) {
        char c;
        while ((c = getchar()) != ctx->cmd_separator) {
                (void)string_mut_add(inp, c);
        }
}

CommandList default_command_list() {
        CommandList cmd_list = new_command_list();

        command_list_mut_add(
            &cmd_list, new_command(new_string_slice("exit"), command_exit));
        command_list_mut_add(
            &cmd_list, new_command(new_string_slice("help"), command_help));

        return cmd_list;
}

void app_run(AppContext *ctx) {
        String input = new_string("");
        printf("Welcome to SIMPLE_SHELL (it's simple)\n");
        printf("\n");
        while (ctx->is_running) {
                printf("> ");
                read_input(&input, ctx);
                printf("received: '%s'\n", input.data);
        }
}
