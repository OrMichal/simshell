#include "def.h"
#include "../parsers/def.h"
#include "execution-report/def.h"
#include "../utils/error/def.h"
#include "callstack/def.h"

InterpretorMetaData new_interpretor_metadata() {
        InterpretorMetaData res;
        res.variables = new_var_registry();
        return res;
}

void delete_interpretor_metadata(InterpretorMetaData *self) {
        delete_var_registry(&self->variables);
}

ExecutionReport handle_execution_error(OpTrieSearchApprox *__approx, ASTNode *__error_node, Error err) {
        ExecutionReport res;

        switch (err) {
                case error_undeclared_operation:
                        res.msg = new_str("Undeclared operation detected.");
                        break;
                case error_invalid_syntax:
                        res.msg = new_str("Syntax error detected");
                        break;
                default:
                        break;
        }

        res.error = err;
        res.cause = __error_node;
        return res;
}

ExecutionReport interpretor_execute(InterpretorMetaData *self, AppContext *__ctx, str *__inp) {
        TokenAST ast = new_ast();
        OpTrieSearchApprox approx;
        ASTNode error_node;

        Error err = build_ast(__inp, __ctx, &ast, &approx, &error_node);
        if (err != error_none) {
                delete_ast(&ast);
                return handle_execution_error(&approx, &error_node, err);
        }

        InstructionCallstack callstack = new_instruction_callstack();
        build_instruction_callstack(ast.root, &callstack);
        err = evaluate_instruction_callstack(&callstack, __ctx, self);

        if (err == error_nullptr_argument) {
                delete_ast(&ast);
                delete_instruction_callstack(&callstack);
                return new_execution_report(err, new_str("syntax error"), NULL);
        }

        delete_instruction_callstack(&callstack);
        delete_ast(&ast);

        return default_report();
}
