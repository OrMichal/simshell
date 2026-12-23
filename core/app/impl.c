#include "def.h"
#include "app-context/def.h"
#include "../../types/string/def.h"
#include "../../interpretor/def.h"
#include <stdio.h>

str read_input(AppContext *__ctx) {
        String buff = new_empty_string();
        char c;
        while ((c = getchar()) != __ctx->cmd_separator) {
                string_mut_add(&buff, c);
        }

        string_delete_whitespaces(&buff);

        str res = new_str(buff.data);
        delete_mut_string(&buff);

        return res;
}

void app_run(AppContext *ctx) {
    printf("Welcome to SIMPLE_SHELL (it's simple)\n");
    printf("\n");

    InterpretorMetaData inter = new_interpretor_metadata();

    while (ctx->is_running) {
        printf("%s |> ", ctx->PWD.raw);
        str inp = read_input(ctx);
        ExecutionReport report = interpretor_execute(&inter, ctx, &inp);
        print_execution_report(&report);

        printf("\n");

        delete_execution_report(&report);
        delete_str(&inp);
    }

    delete_interpretor_metadata(&inter);
}
