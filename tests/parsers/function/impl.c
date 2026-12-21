#include "def.h"
#include "../../../types/string-slice/def.h"
#include "../../../parsers/types/function/def.h"
#include <assert.h>
#include <string.h>

#define __TEST__
__attribute__((visibility("hidden")))
void test_function_parsing() {
        str slice = new_str("fnname(a,b)");
        Function_t fn = function_from_str(&slice);

        assert(strcmp(fn.name.raw, "fnname") == 0);
        assert(strcmp(fn.args.data[0].raw, "a") == 0);
        assert(strcmp(fn.args.data[1].raw, "b") == 0);

        delete_function(&fn);
        delete_str(&slice);

        slice = new_str("fnname(f(x),g(y))");
        fn = function_from_str(&slice);

        assert(strcmp(fn.name.raw, "fnname") == 0);
        assert(strcmp(fn.args.data[0].raw, "f(x)") == 0);
        assert(strcmp(fn.args.data[1].raw, "g(y)") == 0);

        delete_function(&fn);
        delete_str(&slice);

        slice = new_str("fnname(f(f(x),h(x)),g(x(y(w),h(w))))");
        fn = function_from_str(&slice);

        assert(strcmp(fn.name.raw, "fnname") == 0);
        assert(strcmp(fn.args.data[0].raw, "f(f(x),h(x))") == 0);
        assert(strcmp(fn.args.data[1].raw, "g(x(y(w),h(w)))") == 0);

        delete_function(&fn);
        delete_str(&slice);
}
#undef __TEST__
