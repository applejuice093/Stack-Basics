/* test_postfix.c - Tests for the postfix (RPN) evaluator example. */
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

#include "../examples/postfix_eval.h"
#include "../src/stack.h"

/* Evaluates expr and checks both the status and (on success) the value. */
static void expect(const char *expr, PostfixStatus want, int want_value) {
    int got = 12345;
    PostfixStatus st = postfix_eval(expr, &got);
    if (st != want || (want == POSTFIX_OK && got != want_value)) {
        fprintf(stderr, "FAIL: \"%s\" -> status %d value %d (want %d / %d)\n",
                expr, (int)st, got, (int)want, want_value);
    }
    assert(st == want);
    if (want == POSTFIX_OK) assert(got == want_value);
    else assert(got == 12345);  /* failures must leave the output unchanged */
}

int main(void) {
    /* Basic arithmetic and operand order (left operand is pushed first). */
    expect("42", POSTFIX_OK, 42);
    expect("3 4 +", POSTFIX_OK, 7);
    expect("10 4 -", POSTFIX_OK, 6);
    expect("6 7 *", POSTFIX_OK, 42);
    expect("20 6 /", POSTFIX_OK, 3);
    expect("20 6 %", POSTFIX_OK, 2);
    expect("3 4 + 2 *", POSTFIX_OK, 14);
    expect("5 1 2 + 4 * + 3 -", POSTFIX_OK, 14);

    /* Negative numbers, C-style truncating division, extra whitespace. */
    expect("-5 3 *", POSTFIX_OK, -15);
    expect("-7 2 /", POSTFIX_OK, -3);
    expect("  1\t2  +\n", POSTFIX_OK, 3);

    /* Syntax errors. */
    expect("", POSTFIX_SYNTAX_ERROR, 0);
    expect("   ", POSTFIX_SYNTAX_ERROR, 0);
    expect("+", POSTFIX_SYNTAX_ERROR, 0);
    expect("1 +", POSTFIX_SYNTAX_ERROR, 0);
    expect("1 2", POSTFIX_SYNTAX_ERROR, 0);
    expect("1 2 ^", POSTFIX_SYNTAX_ERROR, 0);
    expect("12x 1 +", POSTFIX_SYNTAX_ERROR, 0);
    expect("1 2 ++", POSTFIX_SYNTAX_ERROR, 0);
    expect(NULL, POSTFIX_SYNTAX_ERROR, 0);
    assert(postfix_eval("1", NULL) == POSTFIX_SYNTAX_ERROR);

    /* Division by zero. */
    expect("1 0 /", POSTFIX_DIVIDE_BY_ZERO, 0);
    expect("1 0 %", POSTFIX_DIVIDE_BY_ZERO, 0);

    /* Overflow is detected instead of invoking undefined behaviour. */
    expect("2147483647 1 +", POSTFIX_INT_OVERFLOW, 0);
    expect("-2147483648 1 -", POSTFIX_INT_OVERFLOW, 0);
    expect("65536 65536 *", POSTFIX_INT_OVERFLOW, 0);
    expect("-2147483648 -1 /", POSTFIX_INT_OVERFLOW, 0);
    expect("99999999999", POSTFIX_INT_OVERFLOW, 0);
    expect("2147483647 0 +", POSTFIX_OK, INT_MAX);

    /* STACK_MAX operands fit; one more does not. */
    char buf[4 * (STACK_MAX + 1) + 1];
    for (int n = STACK_MAX; n <= STACK_MAX + 1; ++n) {
        buf[0] = '\0';
        for (int i = 0; i < n; ++i) strcat(buf, "1 ");
        for (int i = 1; i < n; ++i) strcat(buf, "+ ");
        expect(buf, n <= STACK_MAX ? POSTFIX_OK : POSTFIX_TOO_DEEP, n);
    }

    assert(strcmp(postfix_status_str(POSTFIX_DIVIDE_BY_ZERO), "division by zero") == 0);

    printf("Postfix tests passed\n");
    return 0;
}
