#pragma once

#include "../utils/generators/list/def.h"
#include "../core/cmd/command-list/def.h"
#include "../types/string-slice/def.h"
#include "../lexer/grammar/operator/def.h"

typedef struct {
    CommandList internal_commands;
    OperatorList operators;
} TokenDictionary;

TokenDictionary get_token_dictionary();
void token_dictionary_set_internal_commands(TokenDictionary *dict);
void token_dictionary_set_operators(TokenDictionary *dict);

Error token_dictionary_find_command(TokenDictionary *dict, str name, Command *res);
Error token_dictionary_find_operator(TokenDictionary *dict, str name, Operator *res);
