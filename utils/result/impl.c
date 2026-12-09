#include "def.h"

Result new_result_err(Error err) {
    return (Result){ err };
}
