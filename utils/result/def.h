#pragma once

#include "../../utils/error/def.h"

typedef struct {
    Error err;
} Result;

Result new_result_err(Error err);

#define RESULT(T) Result##T

#define RESULT_OK(T, VAL) \
    new_result_##T##_ok((VAL));

#define RESULT_ERR(T, ERR) \
    new_result_##T##_err((ERR))
