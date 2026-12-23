#include "def.h"
#include <stdio.h>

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

Token empty_token() {
        Token tk;

        tk.token_type = token_type_empty;

        return tk;
}

str token_to_str(Token *self) {
        switch (self->token_type) {
                case token_type_string:
                        return new_str(self->text.raw);
                        break;
                case token_type_number:
                        char s[10];
                        sprintf(s, "%d", self->integer);
                        return new_str(s);
                        break;
                case token_type_command:
                        return new_str("function()");
                        break;
                case token_type_empty:
                        return new_str("void");
                        break;
                default:
                        return new_str("unknown string format");
                        break;
        }
}
