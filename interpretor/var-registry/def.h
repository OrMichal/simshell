#pragma once

#include "../../types/string-slice/def.h"
#include "../../lexer/token/def.h"

typedef struct {
        str name;
        Token value;
} Variable;

typedef struct {
        Variable *vars;
        size_t len;
        size_t size;
} VariableRegistry;

Variable new_variable(str __name, Token __value);
void delete_variable(Variable *self);

VariableRegistry new_var_registry();
void delete_var_registry(VariableRegistry *self);
void var_registry_resize(VariableRegistry *self);
void var_registry_add(VariableRegistry *self, Variable __value);
Error var_registry_find(VariableRegistry *self, str __name, Variable *__res);
