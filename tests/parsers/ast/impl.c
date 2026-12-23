#include <stdio.h>
#include <string.h>

#include "def.h"
#include "../../../core/app/def.h"
#include "../../../dict/def.h"
#include "../../../parsers/def.h"

#define MAX_KIDS 4

typedef struct Expected {
        const char *text;
        bool is_command;
        const struct Expected *kids[MAX_KIDS + 1];
} Expected;

#define ARG(s) (&(const Expected){(s), false, {NULL}})
#define CMD(s, ...) (&(const Expected){(s), true, {__VA_ARGS__}})

static bool check(AppContext *ctx, const ASTNode *got, const Expected *want, const char *path) {
        if (!want->is_command) {
                if (got->token.token_type != token_type_string ||
                    strcmp(got->token.text.raw, want->text) != 0) {
                        printf("    %s: expected argument %s\n", path, want->text);
                        return false;
                }
                return true;
        }

        CmdAction action;
        OpTrieSearchApprox approx;
        str str_want = new_str(want->text);
        if (token_dictionary_find_operation(ctx->dict, &str_want, &action, &approx) != error_none) {
                printf("    %s: '%s' is not in the dictionary\n", path, want->text);
                delete_str(&str_want);
                return false;
        }
        delete_str(&str_want);

        if (got->token.token_type != token_type_command ||
            memcmp(&got->token.action, &action, sizeof action) != 0) {
                printf("    %s: expected command %s\n", path, want->text);
                return false;
        }

        size_t n = 0;
        while (want->kids[n]) n++;
        size_t len = got->children ? got->children->len : 0;
        if (len != n) {
                printf("    %s: %s should have %zu children, has %zu\n", path, want->text, n, len);
                return false;
        }

        for (size_t i = 0; i < n; i++) {
                char sub[256];
                snprintf(sub, sizeof sub, "%s/%s[%zu]", path, want->text, i);
                if (!check(ctx, &got->children->data[i], want->kids[i], sub)) return false;
        }

        return true;
}

static bool run_case(AppContext *ctx, const char *input, const Expected *want) {
        printf("%s\n", input);
        fflush(stdout);

        ASTNode root = {0};
        TokenAST ast = {.root = &root};
        OpTrieSearchApprox approx;
        str in = new_str(input);
        ASTNode err_node;

        Error err = build_ast(&in, ctx, &ast, &approx, &err_node);
        if (err != error_none) {
                printf("\tbuild_ast: error %d\n", err);
        }

        bool ok = want ? err == error_none && check(ctx, &root, want, "root")
                       : err != error_none;

        printf("  %s\n", ok ? "PASS" : "FAIL");

        delete_ast_node(ast.root);
        delete_str(&in);

        return ok;
}

void test_ast() {
        AppContext ctx = default_app_ctx();
        TokenDictionary dict = get_token_dictionary();
        ctx.dict = (void *)&dict;

        int failed = 0;
#define TEST(in, want) failed += !run_case(&ctx, (in), (want))

        TEST("/dev", ARG("/dev"));
        TEST("exit()", CMD("exit"));
        TEST("ls(-l)", CMD("ls", ARG("-l")));
        TEST("ls(-l,-i,/dev)", CMD("ls", ARG("-l"), ARG("-i"), ARG("/dev")));
        TEST("grep(\"a.b\")", CMD("grep", ARG("\"a.b\"")));
        TEST("ls(-l).pipe<grep(\"sda\")>",
             CMD("pipe", CMD("ls", ARG("-l")), CMD("grep", ARG("\"sda\""))));
        TEST("ls(-l,-i,/dev).pipe<grep(\"sda\")>.fappend<\"a.txt\">",
             CMD("fappend",
                 CMD("pipe",
                     CMD("ls", ARG("-l"), ARG("-i"), ARG("/dev")),
                     CMD("grep", ARG("\"sda\""))),
                 ARG("\"a.txt\"")));
        TEST("grep(\"a)b\")", CMD("grep", ARG("\"a)b\"")));
        TEST("nosuchcommand(-x)", NULL);

#undef TEST
        delete_token_dictionary(&dict);
        printf("%d test(s) failed\n", failed);
}
