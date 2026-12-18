#include "def.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
#include "../../../types/string-slice/def.h"
#include "../../../utils/generators/def.h"

#define __TEST__
__attribute__((visibility("hidden")))
void test_string_slice_list() {
    LIST(str) list = NEW_LIST(str);

    LIST_ADD(str, &list, new_str("test"));
    LIST_ADD(str, &list, new_str("test2"));
    LIST_ADD(str, &list, new_str("test3"));
    LIST_ADD(str, &list, new_str("test4"));

    assert(strcmp(list.data[0].raw, "test") == 0);
    assert(strcmp(list.data[1].raw, "test2") == 0);
    assert(strcmp(list.data[2].raw, "test3") == 0);
    assert(strcmp(list.data[3].raw, "test4") == 0);

    for (size_t i = 0; i < 20; i++) {
        LIST_ADD(str, &list, new_str("test"));
    }

    assert(list.len == 24);
    LIST_CLEANUP_DELETE(str, &list, delete_str);
}
#undef __TEST__
