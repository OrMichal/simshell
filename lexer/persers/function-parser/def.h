#ifndef PARSER_FUNCTION_PARSER_H
#define PARSER_FUNCTION_PARSER_H

#include "../../../utils/error/def.h"
#include "../../../types/string/def.h"
#include "../../../core/app/app-context/def.h"
#include "../../../core/cmd/command-list/def.h"

Error parse_function_input(String *input, AppContext *ctx, CommandList *cmd_list, Command *res);

#endif
