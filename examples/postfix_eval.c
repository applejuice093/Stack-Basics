/* postfix_eval.c - Second classic stack use case: evaluating postfix
 * (Reverse Polish Notation) expressions, where operators follow their
 * operands, e.g. "3 4 + 2 *" means (3 + 4) * 2.
 *
 * Algorithm: read tokens left to right. Push numbers. For an operator, pop
 * the right operand, then the left one, apply the operator and push the
 * result. A valid expression leaves exactly one value on the stack.
 *
 * Build: make example   Run: ./build/postfix_eval "3 4 + 2 *"
 * Exit status: 0 success, 1 evaluation error, 2 usage error.
 */
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#include "../src/stack.h"
#include "postfix_eval.h"

/* Applies `op` to a and b, detecting int overflow before it happens
 * (signed overflow is undefined behaviour in C). */
static PostfixStatus apply(char op, int a, int b, int *out) {
    switch (op) {
    case '+':
        if ((b > 0 && a > INT_MAX - b) || (b < 0 && a < INT_MIN - b))
            return POSTFIX_INT_OVERFLOW;
        *out = a + b;
        return POSTFIX_OK;
    case '-':
        if ((b < 0 && a > INT_MAX + b) || (b > 0 && a < INT_MIN + b))
            return POSTFIX_INT_OVERFLOW;
        *out = a - b;
        return POSTFIX_OK;
    case '*': {
        long long p = (long long)a * (long long)b;  /* fits: 32x32 -> 64 bits */
        if (p > INT_MAX || p < INT_MIN) return POSTFIX_INT_OVERFLOW;
        *out = (int)p;
        return POSTFIX_OK;
    }
    case '/':
    case '%':
        if (b == 0) return POSTFIX_DIVIDE_BY_ZERO;
        if (a == INT_MIN && b == -1) return POSTFIX_INT_OVERFLOW;
        *out = op == '/' ? a / b : a % b;
        return POSTFIX_OK;
    }
    return POSTFIX_SYNTAX_ERROR;
}

static int is_operator_token(const char *tok, size_t len) {
    return len == 1 && (tok[0] == '+' || tok[0] == '-' || tok[0] == '*' ||
                        tok[0] == '/' || tok[0] == '%');
}

PostfixStatus postfix_eval(const char *expr, int *result) {
    if (!expr || !result) return POSTFIX_SYNTAX_ERROR;

    Stack s;
    stack_init(&s);
    const char *p = expr;

    for (;;) {
        while (isspace((unsigned char)*p)) ++p;
        if (*p == '\0') break;

        const char *tok = p;
        while (*p && !isspace((unsigned char)*p)) ++p;
        size_t len = (size_t)(p - tok);

        if (is_operator_token(tok, len)) {
            int a, b, value;
            if (stack_pop(&s, &b) != STACK_OK || stack_pop(&s, &a) != STACK_OK)
                return POSTFIX_SYNTAX_ERROR;  /* operator without two operands */
            PostfixStatus st = apply(tok[0], a, b, &value);
            if (st != POSTFIX_OK) return st;
            stack_push(&s, value);  /* cannot fail: two values were just popped */
            continue;
        }

        /* Otherwise the token must be a complete integer. */
        char *end;
        errno = 0;
        long v = strtol(tok, &end, 10);
        if (end != p || !(isdigit((unsigned char)tok[len - 1])))
            return POSTFIX_SYNTAX_ERROR;  /* e.g. "12x", "+", "abc" */
        if (errno == ERANGE || v > INT_MAX || v < INT_MIN)
            return POSTFIX_INT_OVERFLOW;
        if (stack_push(&s, (int)v) != STACK_OK) return POSTFIX_TOO_DEEP;
    }

    /* Exactly one value must remain: nothing means empty input, more means
     * missing operators (e.g. "1 2"). */
    if (stack_size(&s) != 1) return POSTFIX_SYNTAX_ERROR;
    stack_pop(&s, result);
    return POSTFIX_OK;
}

const char *postfix_status_str(PostfixStatus status) {
    switch (status) {
    case POSTFIX_OK:             return "ok";
    case POSTFIX_SYNTAX_ERROR:   return "syntax error";
    case POSTFIX_DIVIDE_BY_ZERO: return "division by zero";
    case POSTFIX_INT_OVERFLOW:   return "integer overflow";
    case POSTFIX_TOO_DEEP:       return "too many operands for the stack";
    }
    return "unknown error";
}

#ifndef NO_MAIN
#include "cli_input.h"
int main(int argc, char **argv) {
    if (argc == 2 && (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0)) {
        puts("Evaluates a whitespace-separated postfix expression of integers.");
        puts("Pass the expression as one quoted argument, or use - to read stdin.");
        return 0;
    }
    if (argc != 2) {
        fprintf(stderr, "usage: %s \"postfix expression\"   e.g. \"3 4 + 2 *\"\n",
                argv[0]);
        return 2;
    }
    int result;
    char *owned;
    char *input = cli_expression(argv[1], &owned);
    if (!input) return 1;
    PostfixStatus st = postfix_eval(input, &result);
    free(owned);
    if (st != POSTFIX_OK) {
        fprintf(stderr, "error: %s\n", postfix_status_str(st));
        return 1;
    }
    printf("%d\n", result);
    if (fflush(stdout) == EOF || ferror(stdout)) {
        fprintf(stderr, "error: could not write output\n");
        return 1;
    }
    return 0;
}
#endif
