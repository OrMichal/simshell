#pragma once
#include <stdbool.h>

typedef struct {
  char cmd_separator;
  bool is_running;
  void *dict;

} AppContext;

AppContext default_app_context();
void delete_app_ctx(AppContext *self);
