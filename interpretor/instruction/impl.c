#include "def.h"

Instruction new_instruction(CmdAction __action, ArgsList *__args) {
        Instruction inst;

        inst.action = __action;
        inst.args = *__args;

        return inst;
}

void delete_instruction(Instruction *self) {
        delete_mut_args_list(&self->args);
}

Error execute_instruction(Instruction *self, InterpretorMetaData *__metadata, AppContext *__ctx) {
        return self->action(__ctx, &self->args);
}
