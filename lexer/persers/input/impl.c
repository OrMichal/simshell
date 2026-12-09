#include "def.h"
#include <stdio.h>

DEFINE_LIST(Token)
DEFINE_LIST_HEADER(TokenList)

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
