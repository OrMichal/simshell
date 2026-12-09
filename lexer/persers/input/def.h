#pragma once

#include "../../../types/string/def.h"
#include "../../token/def.h"

DEFINE_LIST_HEADER(Token)
DEFINE_RESULT_HEADER(TokenList)

RESULT(str) read_input();
RESULT(TokenList) tokenize_input(str *input);
