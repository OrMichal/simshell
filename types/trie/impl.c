#include "def.h"

void delete_op_trie_node(OperationTRIENode_t *node) {
        if (node->children) {
                for (size_t i = 0; i < node->children_len; i++) {
                        delete_op_trie_node(&node->children[i]);
                }
        }

        free(node);
}

void op_trie_children_resize(OperationTRIENode_t *self) {
        self->children_size <<= 1;
        self->children = realloc(self->children, sizeof(*self->children) * self->children_size);
}

OperationTRIENode_t new_op_trie_node(char __value) {
        OperationTRIENode_t node;

        node.value = __value;
        node.children = calloc(OP_TRIE_CHILDREN_DEFAULT_SIZE, sizeof(*node.children));
        node.children_len = 0;
        node.children_size = OP_TRIE_CHILDREN_DEFAULT_SIZE;
        node.action = NULL;

        return node;
}

OperationTRIE new_op_trie() {
        OperationTRIE trie;

        trie.children = calloc(OP_TRIE_CHILDREN_DEFAULT_SIZE, sizeof(OperationTRIENode_t));
        trie.children_len = 0;
        trie.children_size = OP_TRIE_CHILDREN_DEFAULT_SIZE;

        return trie;
}

void delete_op_trie_nodes(struct OperationTRIENode *node) {
        if (node->children_len != 0) {
                for (size_t i = 0; i < node->children_len; i++) {
                        delete_op_trie_nodes(&node->children[i]);
                }
        }

        free(node->children);
}

void delete_op_trie(OperationTRIE *self) {
        if (self->children_len != 0) {
                for (size_t i = 0; i < self->children_len; i++) {
                        delete_op_trie_nodes(&self->children[i]);
                }
        }
        free(self->children);
}

Error op_trie_find_node_rec(struct OperationTRIENode *__node, str *__name, size_t __level, struct OperationTRIENode *__res, OpTrieSearchApprox *__approx) {
        if (__level == __name->length) {
                if (__node->action != NULL) {
                        *__res = *__node;
                        return error_none;
                }
        } else {
                for (size_t i = 0; i < __node->children_len; i++) {
                        if (__node->children[i].value == __name->raw[__level]) {
                                return op_trie_find_node_rec(&__node->children[i], __name, __level + 1, __res, __approx);
                        }
                }
        }

        __approx->level = __level;
        __approx->node = __node;
        return error_not_found;
}

Error op_trie_find_node(OperationTRIE *self, str *__name, struct OperationTRIENode *__res, OpTrieSearchApprox *__approx) {
        for (size_t i = 0; i < self->children_len; i++) {
                if (self->children[i].value == __name->raw[0]) {
                        return op_trie_find_node_rec(&self->children[i], __name, 1, __res, __approx);
                }
        }

        __approx->level = 0;
        __approx->node = NULL;
        return error_not_found;
}

void op_trie_add_child(OperationTRIENode_t *__node, OperationTRIENode_t *__value) {
        if (__node->children_len >= __node->children_size) {
                op_trie_children_resize(__node);
        }

        __node->children[__node->children_len++] = *__value;
}

void op_trie_add_rec(struct OperationTRIENode *__node, str *__name, size_t __level, CmdAction *__action) {
        if (__name->length == __level) {
                __node->action = *__action;
                return;
        }

        OperationTRIENode_t new_node = new_op_trie_node(__name->raw[__level]);
        op_trie_add_child(__node, &new_node);

        op_trie_add_rec(&__node->children[__node->children_len - 1], __name, __level + 1, __action);
}

Error op_trie_add(OperationTRIE *self, str *__name, CmdAction __action) {
        if (!self) {
                return error_nullptr_argument;
        }

        if (__name->length == 0) {
                return error_invalid_operation;
        }

        OpTrieSearchApprox approx;
        struct OperationTRIENode found;

        if (op_trie_find_node(self, __name, &found, &approx) == error_none) {
                return error_invalid_operation;
        }

        if (approx.node == NULL) {
                if (self->children_len >= self->children_size) {
                        self->children_size <<= 1;
                        self->children = realloc(self->children, sizeof(*self->children) * self->children_size);
                }

                self->children[self->children_len] = new_op_trie_node(__name->raw[0]);
                approx.node = &self->children[self->children_len++];
                approx.level = 1;
        }

        op_trie_add_rec(approx.node, __name, approx.level, &__action);
        return error_invalid_operation;
}
