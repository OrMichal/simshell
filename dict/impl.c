#include "def.h"
#include <string.h>

DEFINE_LIST(Operator)

#include "../core/commands/base/def.h"

void token_dictionary_set_internal_commands(TokenDictionary *dict) {
    LIST_ADD(Command, &dict->internal_commands, new_command("exit", command_exit));
    LIST_ADD(Command, &dict->internal_commands, new_command("help", command_help));
}

void token_dictionary_set_operators(TokenDictionary *dict) {
    LIST_ADD(Operator, &dict->operators, new_operator(new_str("")));
}

TokenDictionary get_token_dictionary() {
    TokenDictionary res;

    res.internal_commands = NEW_LIST(Command);
    res.operators = NEW_LIST(Operator);

    token_dictionary_set_internal_commands(&res);
    token_dictionary_set_operators(&res);

    return res;
}

RESULT(Command) token_dictionary_find_command(TokenDictionary *dict, str name) {
    for (size_t i = 0; i < dict->internal_commands.len; i++) {
        if (str_eq(&dict->internal_commands.data[i].name, &name)) {
            return RESULT_OK(Command, dict->internal_commands.data[i]);
        }
    }

    return RESULT_ERR(Command, error_not_found);
}

RESULT(Operator) token_dictionary_find_operator(TokenDictionary *dict, str name) {
    for (size_t i = 0; i < dict->operators.len; i++) {
        if (str_eq(&dict->operators.data[i].ident, &name)) {
            return RESULT_OK(Operator, dict->operators.data[i]);
        }
    }

    return RESULT_ERR(Operator, error_not_found);
}
