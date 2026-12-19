#include "def.h"
#include <assert.h>
#include <stdio.h>

DEFINE_LINKED_LIST(int)

#define __TEST__
void test_linked_list() {
    intLinkedList list = new_intLinkedList();
    intLinkedList_add(&list, 10);

    assert(list.head->value == 10 && list.head->next == NULL);
    assert(list.tail->value == 10 && list.tail->next == NULL);

    intLinkedList_add(&list, 11);
    intLinkedList_add(&list, 12);

    assert(list.tail->value == 12 && list.head->next->value == 11);

    Error err = intLinkedList_remove(&list, list.head);
    if (err != error_none) {
            exit(1);
    }

    assert(list.head->value == 11 && list.tail->value == 12);

    err = intLinkedList_remove(&list, list.tail);
    if (err != error_none) {
            exit(1);
    }

    assert(list.head->value == 11 && list.tail->value == 11);

    delete_intLinkedList(&list);
}
#undef __TEST__
