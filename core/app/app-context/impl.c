#include "def.h"
#include "../../../dict/def.h"

AppContext default_app_ctx() {
    AppContext res;

    res.cmd_separator = ';';
    res.is_running = true;

    return res;
}

void delete_app_ctx(AppContext *self) {
        delete_token_dictionary(self->dict);
}
