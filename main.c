#ifndef START_TEST
#include "core/app/def.h"
#endif
#include "tests/def.h"
#include <stdlib.h>

int main(int argc, char **argv) {
#ifdef START_TEST
        for (int i = 0; i < argc; i++) {
                if (strcmp(argv[i], "--test") == 0) {
                        execute_tests();
                }
        }
#endif

#ifndef START_TEST
        AppContext ctx = default_app_ctx();
        app_run(&ctx);
#endif

        return EXIT_SUCCESS;
}
