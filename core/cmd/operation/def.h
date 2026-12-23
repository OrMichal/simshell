#pragma once

#include "../../../types/string-slice/def.h"
#include "../args-list/def.h"
#include "../command/def.h"
#include "../../../lexer/token/def.h"

typedef struct {
        str name;
        CmdAction action;
} Operation;

Operation new_operation(const char *__name, CmdAction __action);
Error evaluate_operation(Operation *__op, ArgsList *args, AppContext *ctx, Token *__return_value);
