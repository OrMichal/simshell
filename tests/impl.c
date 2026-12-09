#include "def.h"
#include "types/string-slice-list/def.h"
#include "types/string-slice/def.h"
#include "types/string/def.h"
#include "types/generators/def.h"

#define __TEST__
void test_string() {
    test_string_init();
    test_string_add();
    test_string_append();
    test_string_slice_list();
}
#undef __TEST__

#define __TEST
void test_string_slice() {
    test_string_slice_init();
}
#undef __TEST__

[[noreturn]]
void execute_tests() {
    test_generators();
    test_string();

    exit(0);
}
