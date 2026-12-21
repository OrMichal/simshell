#include "def.h"
#include "../../../types/string/def.h"
#include <stdio.h>

void delete_function(Function_t *self) {
        delete_str(&self->name);
        delete_cleanup_list_str(&self->args, delete_str);
}

strList parse_function_brackets(str *__str) {
        str cnt = new_str(__str->raw + 1);
        cnt.length--;

        String buff = new_empty_string();
        strList args = new_strList();

        int brack_count = 0;
        for(size_t i = 0; i < cnt.length; i++) {
                if (cnt.raw[i] == '(') {
                        brack_count++;
                }
                else if (cnt.raw[i] == ')') {
                        brack_count--;
                }

                if (brack_count == 0 && cnt.raw[i] == ',') {
                        strList_add(&args, new_str(buff.data));
                        delete_mut_string(&buff);
                        buff = new_empty_string();
                        continue;
                }

                string_mut_add(&buff, cnt.raw[i]);
        }

        if (buff.len != 0) {
                strList_add(&args, new_str(buff.data));
        }

        delete_str(&cnt);
        delete_mut_string(&buff);

        return args;
}

Function_t function_from_str(str *__str) {
        Function_t func;
        String buff = new_empty_string();

        for (char *r = __str->raw; *r != '('; r++) {
                string_mut_add(&buff, *r);
        }

        func.name = new_str(buff.data);
        str brack = new_str(__str->raw + func.name.length);
        func.args = parse_function_brackets(&brack);

        delete_mut_string(&buff);
        delete_str(&brack);

        return func;
}
