#ifndef CMD_ACTION_H
#define CMD_ACTION_H

#include "../../app/app-context/def.h"
#include "../../../types/string-slice/def.h"
#include "../args-list/def.h"

typedef void (*CmdAction)(AppContext *, ArgsList);

typedef struct {
  StringSlice name;
  CmdAction action;
} Command;

const Command new_command(StringSlice name, CmdAction action);

#endif
