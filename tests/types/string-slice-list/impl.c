#include "def.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
#include "../../../types/string-slice/def.h"

#define __TEST__
__attribute__((visibility("hidden")))
void test_string_slice_list() {
    strList list = new_strList();

    strList_add(&list, new_str("test"));
    strList_add(&list, new_str("test2"));
    strList_add(&list, new_str("test3"));
    strList_add(&list, new_str("test4"));

    assert(strcmp(list.data[0].raw, "test") == 0);
    assert(strcmp(list.data[1].raw, "test2") == 0);
    assert(strcmp(list.data[2].raw, "test3") == 0);
    assert(strcmp(list.data[3].raw, "test4") == 0);

    for (size_t i = 0; i < 20; i++) {
        strList_add(&list, new_str("test"));
    }

    assert(list.len == 24);
    delete_cleanup_list_str(&list, delete_str);
}
#undef __TEST__
