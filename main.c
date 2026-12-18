#include "dict/def.h"
#ifndef START_TEST
#include "core/app/def.h"
#endif

#ifdef START_TEST
#include <string.h>
#include <stdlib.h>
#include "tests/def.h"
#endif

int main([[maybe_unused]] int argc, [[maybe_unused]] char **argv) {
#ifdef START_TEST
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--test") == 0) {
                execute_tests();
        }
    }
#endif



#ifndef START_TEST
    AppContext ctx = default_app_ctx();
    TokenDictionary dict = get_token_dictionary();
    ctx.dict = (void *)(&dict);
    app_run(&ctx);
#endif

    return EXIT_SUCCESS;
}
