#include "def.h"
#include "../../../dict/def.h"

AppContext default_app_ctx() {
    AppContext res;

    res.cmd_separator = ';';
    res.is_running = true;
    res.PWD = new_str("/");
    res.PATH = new_str("/bin");

    return res;
}

void delete_app_ctx(AppContext *self) {
        delete_token_dictionary(self->dict);
        delete_str(&self->PATH);
        delete_str(&self->PWD);
}
