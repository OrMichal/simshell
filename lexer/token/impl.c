#pragma once

#include "def.h"

const Token new_text_token(str val) {
    Token t;

    t.token_type = token_type_string;
    t.text = val;

    return (const Token)t;
}

const Token new_command_token(str val) {
    Token t;

    t.token_type = token_type_command;
    t.text = val;

    return (const Token)t;
}

const Token new_argument_token(str val) {
    Token t;

    t.token_type = token_type_argument;
    t.text = val;

    return (const Token)t;
}

const Token new_number_token(int val) {
    Token t;

    t.token_type = token_type_number;
    t.integer = val;

    return (const Token)t;
}
