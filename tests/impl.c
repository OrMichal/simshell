#include "def.h"
#include "types/string-slice-list/def.h"
#include "types/string-slice/def.h"
#include "types/string/def.h"
#include "types/generators/def.h"
#include "parsers/function/def.h"
#include "parsers/ast/def.h"
#include <stdio.h>

#define __TEST__
__attribute__((visibility("hidden")))
void test_string() {
    test_string_init();
    test_string_add();
    test_string_append();
    test_string_slice_list();
    test_string_trimming();

    printf("String tests passed!\n");
}
#undef __TEST__

#define __TEST
__attribute__((visibility("hidden")))
void test_string_slice() {
    test_string_slice_init();
    test_string_slice_split();
    printf("Str tests passed!\n");
}
#undef __TEST__

#define __TEST__
__attribute__((visibility("hidden")))
void test_parsers() {
        test_function_parsing();
        test_ast();

        printf("Parsers tests passed!\n");
}
#undef __TEST__

[[noreturn]]
__attribute__((visibility("hidden")))
void execute_tests() {
        printf("\n");
    test_generators();
    test_string();
    test_string_slice();
    test_parsers();

    printf("\n");
    printf("All tests passed!\n");
    exit(0);
}
