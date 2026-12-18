#pragma once
#include <stdbool.h>

typedef struct {
  char cmd_separator;
  bool is_running;
  void *dict;
} AppContext;

AppContext default_app_context();
