#include "def.h"

Operation new_operation(const char *__name, CmdAction __action) {
        Operation op;

        op.action = __action;
        op.name = new_str(__name);

        return op;
}

Error evaluate_operation(Operation *__op, ArgsList *args, AppContext *ctx, Token *__return_value) {
        return __op->action(ctx, args);
}
