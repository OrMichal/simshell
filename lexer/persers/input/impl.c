#include "def.h"
#include <stdio.h>

#include "../../../types/string-slice/def.h"

DEFINE_LIST(Token)
DEFINE_RESULT(TokenList)
DEFINE_RESULT(str)

RESULT(str) read_input() {
    String res = new_empty_string();
    char c;
    while((c = getchar()) != '\n' || c != '\0') {
        string_mut_add(&res, c);
    }

    return RESULT_OK(str, new_str(res.data));
}

RESULT(TokenList) tokenize_input(str *input) {
    LIST(Token) tokens = NEW_LIST(Token);

    return RESULT_OK(TokenList, tokens);
}
