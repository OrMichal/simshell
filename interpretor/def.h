#pragma once

#include "../types/string-slice/def.h"
#include "../core/app/app-context/def.h"
#include "execution-report/def.h"
#include "var-registry/def.h"

typedef struct {
        VariableRegistry variables;
} InterpretorMetaData;

InterpretorMetaData new_interpretor_metadata();
void delete_interpretor_metadata(InterpretorMetaData *self);

ExecutionReport interpretor_execute(InterpretorMetaData *self, AppContext *__ctx, str *__inp);
