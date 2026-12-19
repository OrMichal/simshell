#include "def.h"
#include <string.h>

#include "../core/commands/base/def.h"

void token_dictionary_set_internal_commands(TokenDictionary *dict) {
    CommandList_add(&dict->internal_commands, new_command("exit", command_exit));
    CommandList_add(&dict->internal_commands, new_command("help", command_help));
}

void token_dictionary_set_operators(TokenDictionary *dict) {
    OperatorList_add(&dict->operators, new_operator(new_str("")));
}

TokenDictionary get_token_dictionary() {
    TokenDictionary res;

    res.internal_commands = new_CommandList();
    res.operators = new_OperatorList();

    token_dictionary_set_internal_commands(&res);
    token_dictionary_set_operators(&res);

    return res;
}

Error token_dictionary_find_command(TokenDictionary *dict, str name, Command *res) {
    for (size_t i = 0; i < dict->internal_commands.len; i++) {
        if (str_eq(&dict->internal_commands.data[i].name, &name)) {
                *res = dict->internal_commands.data[i];
                return error_none;
        }
    }

    return error_not_found;
}

Error token_dictionary_find_operator(TokenDictionary *dict, str name, Operator *res) {
    for (size_t i = 0; i < dict->operators.len; i++) {
        if (str_eq(&dict->operators.data[i].ident, &name)) {
                *res = dict->operators.data[i];
                return error_none;
        }
    }

    return error_not_found;
}
