#ifndef TOKEN_H
#define TOKEN_H

#include "../token-type/def.h"
#include "../../types/string-slice/def.h"

typedef struct {
  TokenType token_type;
  union {
    int integer;
    StringSlice text;
  };
} Token;

const Token new_integer_token(int val);
const Token new_text_token(StringSlice val);
#endif
