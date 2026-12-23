#include "def.h"

Variable new_variable(str __name, Token __value) {
        Variable var;

        var.name = __name;
        var.value = __value;

        return var;
}

void delete_variable(Variable *self) {
        delete_str(&self->name);
}

void delete_var_registry(VariableRegistry *self) {
        for (size_t i = 0; i < self->len; i++) {
                delete_variable(&self->vars[i]);
        }
        free(self->vars);
}

VariableRegistry new_var_registry() {
        VariableRegistry vars;

        vars.len = 0;
        vars.size = 8;
        vars.vars = calloc(vars.size, sizeof(Variable));

        return vars;
}

void var_registry_resize(VariableRegistry *self) {
        self->size <<= 1;
        self->vars = realloc(self->vars, sizeof(Variable) * self->size);
}

void var_registry_add(VariableRegistry *self, Variable __value) {
        if (self->len >= self->size) {
                var_registry_resize(self);
        }

        self->vars[self->len++] = __value;
}

Error var_registry_find(VariableRegistry *self, str __name, Variable *__res) {
        for (size_t i = 0; i < self->len; i++) {
                if (str_eq(&self->vars[i].name, &__name)) {
                        *__res = self->vars[i];
                        return error_none;
                }
        }

        return error_not_found;
}
