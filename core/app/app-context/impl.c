#include "def.h"

__attribute__((constructor)) AppContext default_app_ctx() {
        AppContext res;

        res.cmd_separator = ';';
        res.is_running = true;

        return res;
}
