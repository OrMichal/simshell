#pragma once

#include "../utils/generators/def.h"
#include "../core/cmd/command-list/def.h"

DEFINE_LIST_HEADER(char)

typedef struct {
    LIST(Command) internal_commands;
    LIST(char) special_characters;
} TokenDictionary;

TokenDictionary get_token_dictionary();
