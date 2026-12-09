#include "../../../types/string-slice/def.h"
#include "def.h"
#include <assert.h>
#include <string.h>

#define __TEST__
void test_string_slice_init() {
    str slice = new_str("testing slice");

    assert(strcmp(slice.data, "testing slice") == 0);
    delete_str(&slice);

    slice = new_str_varg("this", " ", " is ", "funny", NULL);
    assert(strcmp(slice.data, "this  is funny") == 0);

    delete_str(&slice);
}
#undef __TEST__
