#include "../../types/string/def.h"
#include "def.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

#define __TEST__
void test_string_init() {
        String str = new_string("text string");

        assert(strcmp(str.data, "text string") == 0);
        delete_mut_string(&str);
}
#undef __TEST__

#define __TEST__
void test_string_add() {
        String str = new_string("");

        string_mut_add(&str, 'a');
        string_mut_add(&str, 'b');
        string_mut_add(&str, 'c');
        string_mut_add(&str, 'd');
        string_mut_add(&str, 'e');
        string_mut_add(&str, 'f');
        string_mut_add(&str, 'g');
        string_mut_add(&str, 'h');
        string_mut_add(&str, 'i');
        string_mut_add(&str, 'j');
        string_mut_add(&str, 'k');

        assert(strcmp(str.data, "abcdefghijk") == 0 && str.len == 11);
        delete_mut_string(&str);
}
#undef __TEST__

#define __TEST__
void test_string_append() {
        String str = new_string("");

        string_mut_append(&str, "hahaha");
        assert(strcmp(str.data, "hahaha") == 0 && str.len == 6);

        string_mut_append(&str, " ");
        assert(strcmp(str.data, "hahaha ") == 0 && str.len == 7);

        string_mut_append(
            &str, " muheheheheheheheheheheheheheheheheheheheheheheeheheehhe");
        assert(
            strcmp(str.data,
                   "hahaha  "
                   "muheheheheheheheheheheheheheheheheheheheheheheeheheehhe") ==
            0);

        delete_mut_string(&str);
}
#undef __TEST__
