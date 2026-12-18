#include "def.h"

DEFINE_LIST(Operator)
DEFINE_RESULT(Operator)

Operator new_operator(str ident) {
    Operator op;

    op.ident = ident;

    return op;
}
