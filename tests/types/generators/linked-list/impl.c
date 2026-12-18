#include "def.h"
#include <assert.h>

DEFINE_LINKED_LIST(int)

#define __TEST__
void test_linked_list() {
    LINKED_LIST(int) list = NEW_LINKED_LIST(int);
    LINKED_LIST_ADD(int, &list, 10);

    assert(list.head->value == 10 && list.head->next == NULL);
    assert(list.tail->value == 10 && list.tail->next == NULL);

    LINKED_LIST_ADD(int, &list, 11);
    LINKED_LIST_ADD(int, &list, 12);

    assert(list.tail->value == 12 && list.head->next->value == 1);

    LINKED_LIST_REMOVE(int, &list, list.head);

    assert(list.head->value == 11 && list.tail->value == 12);

    LINKED_LIST_REMOVE(int, &list, list.tail);
    assert(list.head->value == 11 && list.tail->value == 11);

    DELETE_LINKED_LIST(int, &list);
}
#undef __TEST__
