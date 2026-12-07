#include "def.h"
#include <stdio.h>

Error parse_function_input(String *input, AppContext *ctx,
                           CommandList *cmd_list, Command *res) {
        ArgsList args = new_args_list();
        String fn_name = new_empty_string();

        char c;
        while ((c = getchar()) != '(') {
                string_mut_add(&fn_name, c);
        }
}
