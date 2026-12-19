#include "def.h"
#include "../../../utils/generators/list/def.h"
#include "../generators/linked-list/def.h"
#include <assert.h>
#include <stdio.h>

DEFINE_LIST_HEADER(int)
DEFINE_LIST(int)

#define __TEST__
void test_list_generators() {
    intList list = new_intList();
    assert(list.len == 0);

    for(size_t i = 0; i < 20; i++) {
        intList_add(&list, i);
    }

    for(size_t i = 0; i < 20; i ++) {
        assert(list.data[i] == (int)i);
    }

    delete_list_int(&list);
}
#undef __TEST__

#define __TEST__
void test_generators() {
    test_list_generators();
    printf("List tests passed!\n");

    test_linked_list();
    printf("LinkedList tests passed!\n");
}
#undef __TEST__
