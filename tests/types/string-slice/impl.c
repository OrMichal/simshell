#include "../../../types/string-slice/def.h"
#include "def.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>

#define __TEST__
__attribute__((visibility("hidden")))
void test_string_slice_init() {
    str slice = new_str("testing slice");

    assert(strcmp(slice.raw, "testing slice") == 0);
    delete_str(&slice);

    slice = new_str_varg("this", " ", " is ", "funny", NULL);
    assert(strcmp(slice.raw, "this  is funny") == 0);

    delete_str(&slice);
}
#undef __TEST__

#define __TEST__
__attribute__((visibility("hidden")))
void test_string_slice_split() {
        str slice = new_str("a;b;c");
        strList slices = str_split(&slice, ';');

        assert(strcmp(slices.data[0].raw, "a") == 0);
        assert(strcmp(slices.data[1].raw, "b") == 0);
        assert(strcmp(slices.data[2].raw, "c") == 0);

        delete_cleanup_list_str(&slices, delete_str);
        delete_str(&slice);

        slice = new_str("abc;cde;");
        slices = str_split(&slice, ';');

        assert(strcmp(slices.data[0].raw, "abc") == 0);
        assert(strcmp(slices.data[1].raw, "cde") == 0);

        delete_cleanup_list_str(&slices, delete_str);
        delete_str(&slice);

        slice = new_str("abcde;");
        slices = str_split(&slice, ';');

        assert(strcmp(slices.data[0].raw, "abcde") == 0);

        delete_cleanup_list_str(&slices, delete_str);
        delete_str(&slice);

        slice = new_str("abcde");
        slices = str_split(&slice, ';');

        assert(strcmp(slices.data[0].raw, "abcde") == 0);

        delete_cleanup_list_str(&slices, delete_str);
        delete_str(&slice);
}
#undef __TEST__

#define __TEST__
__attribute__((visibility("hidden")))
void test_string_slice_contains() {
        str slice = new_str("abalwdkjfaklsdjf.lkasdjfjflkjfas");

        assert(str_contains(&slice, '.'));
        delete_str(&slice);

        slice = new_str("awdkljflkwasdsjflak\"sd.jfl\"kasdjf");
        assert(!str_contains(&slice, '.'));
        delete_str(&slice);

        slice = new_str("ls(-l, -s).pipe<grep('.txt$')>");
        assert(str_contains_chars(&slice, ".()"));
        delete_str(&slice);
}
#undef __TEST__
