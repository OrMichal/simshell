#include "../../../types/string-slice/def.h"
#include "def.h"
#include <assert.h>
#include <string.h>

void test_string_slice_init() {
        StringSlice slice = new_string_slice("testing slice");

        assert(strcmp(slice.data, "testing slice") == 0);
        assert(strcmp(string_slice_get_data(&slice), "testing slice") == 0);
}
