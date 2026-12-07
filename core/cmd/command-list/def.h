#ifndef CMD_COMMAND_LIST_H
#define CMD_COMMAND_LIST_H

#include "../command/def.h"
#include "../args-list/def.h"
#include "../../../utils/error/def.h"

typedef struct {
  Command *data;
  size_t len;
  size_t size;
} CommandList;

CommandList new_command_list();
void delete_mut_command_list(CommandList *self);
Error command_list_get(const CommandList *self, StringSlice name, Command *res);
void command_list_mut_add(CommandList *self, Command val);
void command_list_mut_resize(CommandList *self);

#endif
