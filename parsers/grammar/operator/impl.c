#include "def.h"

DEFINE_LIST(Operator)

Operator new_operator(str ident) {
    Operator op;

    op.ident = ident;

    return op;
}
