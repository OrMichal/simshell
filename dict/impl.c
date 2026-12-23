#include "def.h"
#include "../core/commands/base/def.h"

void token_dictionary_set_operations(TokenDictionary *dict) {
        str name = new_str("exit");
        op_trie_add(&dict->trie, &name, command_exit);
        delete_str(&name);

        name = new_str("help");
        op_trie_add(&dict->trie, &name, command_help);

        delete_str(&name);

        name = new_str("cd");
        op_trie_add(&dict->trie, &name, command_cd);

        delete_str(&name);
}

void delete_token_dictionary(TokenDictionary *self) {
        delete_op_trie(&self->trie);
}

TokenDictionary get_token_dictionary() {
    TokenDictionary res;

    res.trie = new_op_trie();

    token_dictionary_set_operations(&res);

    return res;
}

Error token_dictionary_find_operation(TokenDictionary *self, str *__name, CmdAction *__action, OpTrieSearchApprox *__approx) {
        OperationTRIENode_t node;
        Error err = op_trie_find_node(&self->trie, __name, &node, __approx);

        if (err != error_none) {

        }

        *__action = node.action;

        return error_none;
}
