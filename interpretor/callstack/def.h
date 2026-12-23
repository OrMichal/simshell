#pragma once

#include "../../utils/generators/linked-list/def.h"
#include "../../core/cmd/command/def.h"
#include "../instruction/def.h"

DEFINE_LINKED_LIST_HEADER(Instruction)

typedef struct {
        InstructionLinkedList data;
} InstructionCallstack;

InstructionCallstack new_instruction_callstack();
void delete_instruction_callstack(InstructionCallstack *self);
void instruction_callstack_push(InstructionCallstack *self, Instruction __instruction);
Error instruction_callstack_pop(InstructionCallstack *self, Instruction *__res);
Error instruction_callstack_peek(InstructionCallstack *self, Instruction *__res);
void build_instruction_callstack(TokenASTNode_t *__node, InstructionCallstack *__stack);
Error evaluate_instruction_callstack(InstructionCallstack *self, AppContext *__ctx, InterpretorMetaData *__meta_data);
