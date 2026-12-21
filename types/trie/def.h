#pragma once

#include "../../utils/generators/list/def.h"
#include "../../types/string-slice/def.h"
#include "../../core/cmd/operation/def.h"

#define OP_TRIE_CHILDREN_DEFAULT_SIZE 8

typedef struct OperationTRIENode {
        char value;
        CmdAction action;
        struct OperationTRIENode *children;
        size_t children_len;
        size_t children_size;
} OperationTRIENode_t;

typedef struct {
        OperationTRIENode_t *children;
        size_t children_len;
        size_t children_size;
} OperationTRIE;

typedef struct {
        struct OperationTRIENode *node;
        size_t level;
} OpTrieSearchApprox;

OperationTRIE new_op_trie();
void delete_op_trie(OperationTRIE *self);
void delete_op_trie_node(OperationTRIENode_t *node);
Error op_trie_add(OperationTRIE *self, str *__name, CmdAction __action);
void op_trie_add_child(OperationTRIENode_t *__node, OperationTRIENode_t *__value);
void op_trie_children_resize(OperationTRIENode_t *self);
Operation op_trie_find_operation(OperationTRIE *self, str *__name, str *__approx);
Error op_trie_find_node(OperationTRIE *self, str *__name, struct OperationTRIENode *__res, OpTrieSearchApprox *__approx);
