#include "def.h"
#include <stdio.h>

#include "../../../types/string-slice/def.h"

DEFINE_LIST(Token)

Error read_input(str *res) {
        String tmp = new_empty_string();
        char c;
        while((c = getchar()) != '\n') {
                string_mut_add(&tmp, c);
        }

        *res = new_str(tmp.data);
        return error_none;
}

Error tokenize_input(str *input, TokenList *res) {
    TokenList tokens = new_TokenList();

    *res = tokens;
    return error_none;
}
