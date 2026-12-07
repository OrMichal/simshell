#include "def.h"
#include "types/string-slice-list/def.h"
#include "types/string-slice/def.h"
#include "types/string/def.h"

void test_string() {
        test_string_init();
        test_string_add();
        test_string_append();
        test_string_slice_list();
}

void test_string_slice() { (void)test_string_slice_init(); }

[[noreturn]]
void execute_tests() {
        (void)test_string();

        (void)exit(0);
}
