#include "def.h"
#include "../dict/def.h"
#include "token/def.h"
#include <stdlib.h>
#include <stdint.h>

Token tokenize_str(str *__str, TokenDictionary *dict) {
        CmdAction action;
        OpTrieSearchApprox _;
        if(token_dictionary_find_operation(dict, __str, &action, &_) == error_none) {
                return new_command_token(action);
        }

        char *end = NULL;
        int64_t num = strtol(__str->raw, &end, 10);
        if (end != __str->raw && *end == '\0') {
                return new_number_token((int)num);
        }

        return new_text_token(__str);
}
