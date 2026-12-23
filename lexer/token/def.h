#pragma once

#include "../token-type/def.h"
#include "../../types/string-slice/def.h"
#include "../../core/cmd/command/def.h"

typedef struct {
    TokenType token_type;
    union {
        int integer;
        str text;
        CmdAction action;
    };
} Token;

Token empty_token();
Token new_number_token(int val);
Token new_text_token(str *val);
Token new_command_token(CmdAction action);
str token_to_str(Token *self);
