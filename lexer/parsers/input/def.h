#pragma once

#include "../../../types/string/def.h"
#include "../../token/def.h"

DEFINE_LIST_HEADER(Token)

Error read_input(str *res);
Error tokenize_input(str *input, TokenList *res);
