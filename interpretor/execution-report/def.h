#pragma once

#include "../../utils/error/def.h"
#include "../../types/string-slice/def.h"
#include "../../parsers/ast/def.h"

typedef struct {
        Error error;
        str msg;
        ASTNode *cause;
} ExecutionReport;

ExecutionReport default_report();
ExecutionReport new_execution_report(Error __error, str __msg, ASTNode *__cause);
void delete_execution_report(ExecutionReport *self);
void print_execution_report(ExecutionReport *self);
