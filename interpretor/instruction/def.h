#pragma once

#include "../../core/cmd/command/def.h"
#include "../../interpretor/def.h"

typedef struct {
        CmdAction action;
        ArgsList args;
} Instruction;

Instruction new_instruction(CmdAction __action, ArgsList *__args);
void delete_instruction(Instruction *self);
Error execute_instruction(Instruction *self, InterpretorMetaData *__metadata, AppContext *__ctx);
