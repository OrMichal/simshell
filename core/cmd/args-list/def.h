#ifndef CMD_ARGS_LIST_H
#define CMD_ARGS_LIST_H

#include "../../../types/string-slice/def.h"
#include <stdlib.h>

typedef struct {
  StringSlice *data;
  size_t len;
  size_t size;
} ArgsList;

ArgsList new_args_list();
void args_list_mut_add(ArgsList *self, StringSlice slice);
void delete_mut_args_list(ArgsList *self);
void args_list_mut_resize(ArgsList *self);

#endif
