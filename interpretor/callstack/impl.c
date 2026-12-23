#include "def.h"
#include "../../parsers/ast/def.h"
#include "../../interpretor/instruction/def.h"
#include "../../core/commands/base/def.h"

DEFINE_LINKED_LIST(Instruction)

InstructionCallstack new_instruction_callstack() {
        InstructionCallstack stack;

        stack.data = new_InstructionLinkedList();

        return stack;
}

void delete_instruction_callstack(InstructionCallstack *self) {
        if (!self->data.head) return;

        delete_cleanup_InstructionLinkedList(&self->data, delete_instruction);
}

void instruction_callstack_push(InstructionCallstack *self, Instruction __instruction) {
        InstructionLinkedList_add(&self->data, __instruction);
}

Error instruction_callstack_pop(InstructionCallstack *self, Instruction *__res) {
        if (!self->data.head) {
                return error_invalid_operation;
        }


        *__res = self->data.tail->value;
        return InstructionLinkedList_cleanup_remove(&self->data, self->data.tail, delete_instruction);
}


Error instruction_callstack_peek(InstructionCallstack *self, Instruction *__res) {
        if (self->data.head == NULL) {
                return error_invalid_operation;
        }


        *__res = self->data.tail->value;
        return error_none;
}

void build_instruction_callstack(TokenASTNode_t *node, InstructionCallstack *stack) {
        if (!node || node->token.token_type != token_type_command) return;

        size_t len = node->children ? node->children->len : 0;

        ArgsList args = new_args_list();
        for (size_t i = 0; i < len; i++) {
                Token *tk = &node->children->data[i].token;
                if (tk->token_type != token_type_command) {
                        args_list_mut_add(&args, token_to_str(tk));
                }
        }

        CmdAction cmd = node->token.action ? node->token.action : command_invalid;

        instruction_callstack_push(stack, new_instruction(cmd, &args));

        for (size_t i = len; i > 0; i--) {
                build_instruction_callstack(&node->children->data[i], stack);
        }
}

Error evaluate_instruction_callstack(InstructionCallstack *self, AppContext *__ctx, InterpretorMetaData *__meta_data) {
        if (!self->data.head) return error_nullptr_argument;

        Instruction inst;
        while (instruction_callstack_pop(self, &inst) != error_invalid_operation) {
                return execute_instruction(&inst, __meta_data, __ctx);
        }

        return error_none;
}
