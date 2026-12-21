#pragma once

#include "../utils/generators/list/def.h"
#include "../core/cmd/command-list/def.h"
#include "../types/string-slice/def.h"
#include "../parsers/grammar/operator/def.h"
#include "../types/trie/def.h"

typedef struct {
        OperationTRIE trie;
} TokenDictionary;

TokenDictionary get_token_dictionary();
void delete_token_dictionary(TokenDictionary *self);
void token_dictionary_set_operations(TokenDictionary *dict);
Error token_dictionary_find_operation(TokenDictionary *self, str *__name, CmdAction *__action, OpTrieSearchApprox *__approx);
