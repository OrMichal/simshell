#pragma once

#include "../../app/app-context/def.h"
#include "../../../types/string-slice/def.h"
#include "../args-list/def.h"

typedef void (*CmdAction)(AppContext *, ArgsList);

typedef struct {
  str name;
  CmdAction action;
  bool allowed;
} Command;

DEFINE_RESULT_HEADER(Command)

const Command new_command(const char *name, CmdAction action);
