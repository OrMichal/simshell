#include "def.h"
#include <endian.h>
#include <stdlib.h>

DEFINE_LIST(ASTNode)

TokenASTNode_t new_ast_node(Token parent, ASTNodeList *params) {
        TokenASTNode_t node;

        node.children = params;
        node.token = parent;

        return node;
}

TokenAST new_ast() {
        TokenAST ast;

        ast.root = malloc(sizeof *ast.root);

        return ast;
}

void delete_ast_node(ASTNode *node) {
        if (node->token.token_type == token_type_string) {
                delete_str(&node->token.text);
        }

        if (node->children) {
                for (size_t i = 0; i < node->children->len; i++) {
                        delete_ast_node(&node->children->data[i]);
                }
                delete_list_ASTNode(node->children);
                free(node->children);
                node->children = NULL;
        }
}

void delete_ast(TokenAST *self) {
        if (!self || !self->root) return;

        delete_ast_node(self->root);
        free(self->root);
        self->root = NULL;
}

Error ast_add(TokenASTNode_t *parent, TokenASTNode_t item) {
        if (!parent) {
                return error_nullptr_argument;
        }

        *parent = item;

        return error_none;
}
