#include "def.h"
#include "../../../utils/generators/def.h"
#include <assert.h>

DEFINE_LIST_HEADER(int)
DEFINE_LIST(int)

#define __TEST__
void test_list_generators() {
    intList list = new_list_int();
    assert(list.len == 0);

    for(size_t i = 0; i < 20; i++) {
        LIST_ADD(int, &list, i);
    }

    for(size_t i = 0; i < 20; i ++) {
        assert(list.data[i] == (int)i);
    }

    LIST_DELETE(int, &list);
}
#undef __TEST__

#define __TEST__
void test_generators() {
    test_list_generators();
}
#undef __TEST__
