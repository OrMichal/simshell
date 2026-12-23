#include "def.h"
#include <stdio.h>
#include <string.h>

ExecutionReport default_report() {
        ExecutionReport rep;

        rep.cause = NULL;
        rep.error = error_none;
        rep.msg = new_str("");

        return rep;
}

void delete_execution_report(ExecutionReport *self) {
        delete_str(&self->msg);
}

ExecutionReport new_execution_report(Error __error, str __msg, ASTNode *__cause) {
        ExecutionReport rep;

        rep.cause = __cause;
        rep.msg = __msg;
        rep.error = __error;

        return rep;
}

str get_interpretor_err(Error *err) {
        switch (*err) {
                case error_none:
                        return new_str("");
                        break;
                case error_invalid_syntax:
                        return new_str("invalid syntax");
                        break;
                case error_undeclared_operation:
                        return new_str("undeclared operation");
                        break;
        }
}

str get_cause_str(ASTNode *node) {
        switch (node->token.token_type) {
                case token_type_string:
                        return new_str(node->token.text.raw);
                        break;
                case token_type_number:
                        char str[10];
                        sprintf(str, "%d", node->token.integer);

                        return new_str(str);
                        break;
                default:
                        return new_str("unknown");
                        break;
        }

        return new_str("");
}

void print_execution_report(ExecutionReport *self) {
        if (self->error == error_none) return;

        str err_msg = get_interpretor_err(&self->error);
        str cause_name = self->cause ? get_cause_str(self->cause) : new_str("unknown");

        printf("%s\n", err_msg.raw);
        printf("\n");
        printf("\tcaused by: %s\n", cause_name.raw);
        printf("\t%s\n", self->msg.raw);

        delete_str(&err_msg);
        delete_str(&cause_name);
}
