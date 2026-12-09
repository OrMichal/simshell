#pragma once

#include "../token-type/def.h"
#include "../../types/string-slice/def.h"

typedef struct {
    TokenType token_type;
    union {
        int integer;
        str text;
    };
} Token;

const Token new_number_token(int val);
const Token new_text_token(str val);
const Token new_command_token(str name);
const Token new_argument_token(str value);

#define TEXT_TOKEN(VAL) new_text_token(new_str((VAL)))
#define NUMBER_TOKEN(VAL) new_number_token((VAL))
#define CMD_TOKEN(VAL) new_command_token((VAL))
#define ARG_TOKEN(VAL) new_argument_token((VAL))
