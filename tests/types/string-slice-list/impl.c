#include "../../../types/string-slice-array/def.h"
#include "../../types/string-slice/def.h"
#include "def.h"
#include <assert.h>
#include <string.h>

__attribute__((visibility("hidden")))
void test_string_slice_list() {
        StringSliceList list = new_string_slice_list();

        string_slice_list_add(&list, new_string_slice("test"));
        string_slice_list_add(&list, new_string_slice("test2"));
        string_slice_list_add(&list, new_string_slice("test3"));
        string_slice_list_add(&list, new_string_slice("test4"));

        assert(strcmp(list.data[0].data, "test") == 0);
        assert(strcmp(list.data[1].data, "test2") == 0);
        assert(strcmp(list.data[2].data, "test3") == 0);
        assert(strcmp(list.data[3].data, "test4") == 0);

        for (size_t i = 0; i < 20; i++) {
                string_slice_list_add(&list, new_string_slice("test"));
        }

        assert(list.count == 24);
}
