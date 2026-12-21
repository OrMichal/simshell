#include "def.h"

Token new_text_token(str *val) {
    Token t;

    t.token_type = token_type_string;
    t.text = new_str(val->raw);

    return t;
}

Token new_command_token(CmdAction action) {
    Token t;

    t.token_type = token_type_command;
    t.action = action;

    return t;
}

Token new_number_token(int val) {
    Token t;

    t.token_type = token_type_number;
    t.integer = val;

    return t;
}
