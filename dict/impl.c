#include "def.h"

DEFINE_LIST(char)

#include "../core/commands/base/def.h"

TokenDictionary get_token_dictionary() {
    TokenDictionary res;

    res.internal_commands = NEW_LIST(Command);
    res.special_characters = NEW_LIST(char);

    LIST_ADD(Command, &res.internal_commands, new_command("exit", command_exit));
    LIST_ADD(Command, &res.internal_commands, new_command("help", command_help));

    return res;
}
