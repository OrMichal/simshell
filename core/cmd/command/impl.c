#include "../../../types/string-slice/def.h"
#include "def.h"

const Command new_command(StringSlice name, CmdAction action) {
        return (Command){name, action};
}
