#include "../../../types/string-slice/def.h"
#include "def.h"


Command new_command(const char *name, CmdAction action) {
    return (Command){new_str(name), action};
}
