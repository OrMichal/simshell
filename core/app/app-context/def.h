#pragma once
#include <stdbool.h>

typedef struct {
  char cmd_separator;
  bool is_running;
} AppContext;

AppContext default_app_context();
