#pragma once
#include "ast/def.h"
#include "../core/app/app-context/def.h"
#include "../types/trie/def.h"

typedef enum {
        input_type_shell_function = 1,
        input_type_function = 2,
        input_type_argument = 4
} InputType;

Error build_ast(str *__inp, AppContext *__ctx, TokenAST *__res, OpTrieSearchApprox *__approx, ASTNode *__error_node);
InputType get_input_type(str *__inp);
