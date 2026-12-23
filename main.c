#include <stdlib.h>
#include "core/app/app-context/def.h"

#ifndef START_TEST
#include "dict/def.h"
#include "core/app/def.h"
#endif

#ifdef START_TEST
#include "tests/def.h"
#include <string.h>
#include <stdio.h>
#endif

int main([[maybe_unused]] int argc, [[maybe_unused]] char **argv) {
#ifdef START_TEST
        for (int i = 0; i < argc; i++) {
                if (strcmp(argv[i], "--test") == 0) {
                        execute_tests();
                }
        }
#else
        AppContext ctx = default_app_ctx();
        TokenDictionary dict = get_token_dictionary();
        ctx.dict = (void *)(&dict);
        app_run(&ctx);
        delete_app_ctx(&ctx);
#endif

        return EXIT_SUCCESS;
}
