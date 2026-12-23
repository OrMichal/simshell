#include "def.h"
#include "ast/def.h"
#include "../dict/def.h"
#include "../lexer/def.h"
#include "../parsers/types/function/def.h"
#include "../types/string/def.h"

InputType get_input_type(str *__inp) {
        for (char *c = __inp->raw; *c != '\0'; c++) {
                if (*c == '<') return input_type_shell_function;
                else if (*c == '(') return input_type_function;
        }

        return input_type_argument;
}

strList str_split_functions(str *__str) {
        String buff = new_empty_string();
        strList slices = new_strList();

        int sfn_bracks = 0;
        int fn_bracks = 0;

        for (char *c = __str->raw; *c != '\0'; c++) {
                switch (*c) {
                        case '<':
                                sfn_bracks++;
                                break;
                        case '>':
                                sfn_bracks--;
                                break;
                        case '(':
                                fn_bracks++;
                                break;
                        case ')':
                                fn_bracks--;
                                break;
                }

                if (fn_bracks == 0 && sfn_bracks == 0 && *c == '.') {
                        strList_add(&slices, new_str(buff.data));
                        delete_mut_string(&buff);
                        buff = new_empty_string();
                        continue;
                }

                string_mut_add(&buff, *c);
        }

        if (buff.len != 0) {
                strList_add(&slices, new_str(buff.data));
        }

        delete_mut_string(&buff);

        return slices;
}

[[nodiscard("Return value not handled")]]
Error build_ast_rec(str *inp, AppContext *ctx, ASTNode *__node, OpTrieSearchApprox *__approx, ASTNode *__error_node) {
        if (!__node) return error_nullptr_argument;

        InputType inp_type = get_input_type(inp);

        if (inp_type == input_type_argument && __node) {
                Token tk = tokenize_str(inp, (TokenDictionary *)ctx->dict);
                *__node = new_ast_node(tk, NULL);
                return error_none;
        }

        strList functions = str_split_functions(inp);

        if (functions.len > 1) {
                for (size_t i = 0; i < functions.len && functions.len > 1; i++) {
                        Error err = build_ast_rec(&functions.data[i], ctx, __node, __approx, __error_node);
                        if (err != error_none) {
                                delete_cleanup_list_str(&functions, delete_str);
                                *__error_node = *__node;
                                return err;
                        }
                }
                delete_cleanup_list_str(&functions, delete_str);
                return error_none;
        }

        delete_cleanup_list_str(&functions, delete_str);

        Function_t fn = function_from_str(inp);
        CmdAction action;
        str op_name = new_str(fn.name.raw);

        if (token_dictionary_find_operation(ctx->dict, &op_name, &action, __approx) != error_none) {
                delete_function(&fn);
                delete_str(&op_name);
                *__error_node = *__node;
                return error_undeclared_operation;
        }

        delete_str(&op_name);

        Token tk = new_command_token(action);

        ASTNodeList *list = malloc(sizeof *list);
        *list = new_ASTNodeList();

        size_t first = 0;
        if (inp_type == input_type_shell_function) {
                ASTNodeList_add(list, *__node);
                first = 1;
        }

        __node->token = tk;
        __node->children = list;

        for (size_t i = 0; i < fn.args.len; i++) {
                ASTNodeList_add(list, (ASTNode){0});
        }

        for (size_t i = 0; i < fn.args.len; i++) {
                Error err = build_ast_rec(&fn.args.data[i], ctx, &list->data[first + 1], __approx, __error_node);
                if (err != error_none) {
                        delete_function(&fn);
                        *__error_node = list->data[first + 1];
                        return err;
                }
        }

        delete_function(&fn);
        return error_none;
}

Error build_ast(str *__inp, AppContext *__ctx, TokenAST *__res, OpTrieSearchApprox *__approx, ASTNode *__error_node) {
        return build_ast_rec(__inp, __ctx, __res->root, __approx, __error_node);
}
