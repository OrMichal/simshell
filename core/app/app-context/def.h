#pragma once
#include <stdbool.h>
#include "../../../types/string-slice/def.h"

typedef struct {
  char cmd_separator;
  bool is_running;
  void *dict;
  str PATH;
  str PWD;
} AppContext;

AppContext default_app_context();
void delete_app_ctx(AppContext *self);
