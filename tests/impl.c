#include "def.h"
#include "types/string-slice-list/def.h"
#include "types/string-slice/def.h"
#include "types/string/def.h"
#include "types/generators/def.h"
#include <stdio.h>

#define __TEST__
void test_string() {
    test_string_init();
    test_string_add();
    test_string_append();
    test_string_slice_list();
    printf("String tests passed!\n");
}
#undef __TEST__

#define __TEST
void test_string_slice() {
    test_string_slice_init();
    test_string_slice_split();
    printf("Str tests passed!\n");
}
#undef __TEST__

[[noreturn]]
void execute_tests() {
    test_generators();
    test_string();
    test_string_slice();

    printf("\n");
    printf("All tests passed!\n");
    exit(0);
}
