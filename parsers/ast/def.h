#pragma once

#include "../../utils/generators/list/def.h"
#include "../../lexer/token/def.h"

typedef struct TokenASTNode ASTNode;

DEFINE_LIST_HEADER(ASTNode);

typedef struct TokenASTNode {
        Token token;
        ASTNodeList *children;
} TokenASTNode_t;

TokenASTNode_t new_ast_node(Token parent, ASTNodeList *params);
void delete_ast_node(ASTNode *node);

typedef struct {
        TokenASTNode_t *root;
} TokenAST;

TokenAST new_ast();
void delete_ast(TokenAST *self);
Error ast_add(TokenASTNode_t *parent, TokenASTNode_t item);
