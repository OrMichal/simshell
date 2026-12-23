#pragma once

#include "../../app/app-context/def.h"
#include "../../../types/string-slice/def.h"
#include "../args-list/def.h"

typedef Error (*CmdAction)(AppContext *, ArgsList *);

typedef struct {
  str name;
  CmdAction action;
  bool allowed;
} Command;

Command new_command(const char *name, CmdAction action);
