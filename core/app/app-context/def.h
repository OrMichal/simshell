#ifndef APP_CONTEXT_H
#define APP_CONTEXT_H
#include <stdbool.h>

typedef struct {
  char cmd_separator;
  bool is_running;
} AppContext;

__attribute__((constructor))
AppContext default_app_context();

#endif
