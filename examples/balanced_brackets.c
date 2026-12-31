/* balanced_brackets.c - Classic stack use case: check that (), [] and {}
 * are properly nested in a string.
 *
 * Build: make example   Run: ./build/balanced_brackets "{[()]}"
 * Exit status: 0 balanced, 1 not balanced, 2 usage error, 3 nested deeper
 * than the stack can hold (STACK_MAX).
 */
#include <stdio.h>

#include "../src/stack.h"
#include "balanced_brackets.h"

static int matches(int open, int close) {
    return (open == '(' && close == ')') || (open == '[' && close == ']') ||
           (open == '{' && close == '}');
}

int is_balanced(const char *text) {
    if (!text) return BRACKETS_ERROR;
    Stack s;
    stack_init(&s);
    for (const char *p = text; *p; ++p) {
        int top;
        switch (*p) {
        case '(': case '[': case '{':
            /* Too deep for the stack: that says nothing about whether the
             * text is balanced, so do not report it as unbalanced. */
            if (stack_push(&s, *p) != STACK_OK) return BRACKETS_ERROR;
            break;
        case ')': case ']': case '}':
            if (stack_pop(&s, &top) != STACK_OK || !matches(top, *p))
                return BRACKETS_UNBALANCED;
            break;
        }
    }
    /* Leftover openers mean unbalanced. */
    return stack_is_empty(&s) ? BRACKETS_BALANCED : BRACKETS_UNBALANCED;
}

#ifndef NO_MAIN
#include "cli_input.h"
int main(int argc, char **argv) {
    if (argc == 2 && (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0)) {
        puts("Checks whether (), [] and {} are properly nested.");
        puts("Pass the expression as one quoted argument, or use - to read stdin.");
        return 0;
    }
    if (argc != 2) {
        fprintf(stderr, "usage: %s \"expression\"\n", argv[0]);
        return 2;
    }
    char *owned;
    char *input = cli_expression(argv[1], &owned);
    if (!input) return 1;
    int result = is_balanced(input);
    free(owned);
    if (result == BRACKETS_ERROR) {
        fprintf(stderr, "error: brackets nested deeper than %d levels\n",
                STACK_MAX);
        return 3;
    }
    printf("%s\n", result == BRACKETS_BALANCED ? "balanced" : "not balanced");
    if (fflush(stdout) == EOF || ferror(stdout)) {
        fprintf(stderr, "error: could not write output\n");
        return 1;
    }
    return result == BRACKETS_BALANCED ? 0 : 1;
}
#endif
