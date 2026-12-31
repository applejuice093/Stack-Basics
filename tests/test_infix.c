/* test_infix.c - Tests for the infix-to-postfix (shunting-yard) example. */
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "../examples/infix_to_postfix.h"
#include "../examples/postfix_eval.h"
#include "../src/stack.h"

/* Converts infix and checks both the status and (on success) the output. */
static void expect(const char *infix, InfixStatus want, const char *want_out) {
    char out[512];
    InfixStatus st = infix_to_postfix(infix, out, sizeof out);
    if (st != want || (want == INFIX_OK && strcmp(out, want_out) != 0)) {
        fprintf(stderr, "FAIL: \"%s\" -> status %d \"%s\" (want %d \"%s\")\n",
                infix ? infix : "(null)", (int)st, st == INFIX_OK ? out : "",
                (int)want, want_out ? want_out : "");
    }
    assert(st == want);
    if (want == INFIX_OK) assert(strcmp(out, want_out) == 0);
}

/* Converts infix, evaluates the postfix result and checks the value. */
static void expect_value(const char *infix, int want) {
    char out[512];
    int value = 0;
    assert(infix_to_postfix(infix, out, sizeof out) == INFIX_OK);
    assert(postfix_eval(out, &value) == POSTFIX_OK);
    if (value != want)
        fprintf(stderr, "FAIL: \"%s\" = %d (want %d)\n", infix, value, want);
    assert(value == want);
}

int main(void) {
    /* Precedence, associativity and parentheses. */
    expect("42", INFIX_OK, "42");
    expect("3 + 4", INFIX_OK, "3 4 +");
    expect("3 + 4 * 2", INFIX_OK, "3 4 2 * +");
    expect("(3 + 4) * 2", INFIX_OK, "3 4 + 2 *");
    expect("10 - 4 - 3", INFIX_OK, "10 4 - 3 -");
    expect("8 / 2 % 3", INFIX_OK, "8 2 / 3 %");
    expect("((1))", INFIX_OK, "1");
    expect("1*(2+3)*4", INFIX_OK, "1 2 3 + * 4 *");

    /* Negative numbers and optional whitespace. */
    expect("-5 * 3", INFIX_OK, "-5 3 *");
    expect("3--4", INFIX_OK, "3 -4 -");
    expect("2 * (-1 + 4)", INFIX_OK, "2 -1 4 + *");
    expect("  7\t+\n1 ", INFIX_OK, "7 1 +");

    /* Syntax errors. */
    expect("", INFIX_SYNTAX_ERROR, NULL);
    expect("   ", INFIX_SYNTAX_ERROR, NULL);
    expect("1 +", INFIX_SYNTAX_ERROR, NULL);
    expect("+ 1", INFIX_SYNTAX_ERROR, NULL);
    expect("- 1", INFIX_SYNTAX_ERROR, NULL);  /* minus must touch the number */
    expect("1 2", INFIX_SYNTAX_ERROR, NULL);
    expect("1 * / 2", INFIX_SYNTAX_ERROR, NULL);
    expect("(1 + 2", INFIX_SYNTAX_ERROR, NULL);
    expect("1 + 2)", INFIX_SYNTAX_ERROR, NULL);
    expect("()", INFIX_SYNTAX_ERROR, NULL);
    expect("2(3)", INFIX_SYNTAX_ERROR, NULL);
    expect("2 ^ 3", INFIX_SYNTAX_ERROR, NULL);
    expect("x + 1", INFIX_SYNTAX_ERROR, NULL);
    expect(NULL, INFIX_SYNTAX_ERROR, NULL);

    /* Output buffer handling: exact fit works, one byte less does not. */
    char small[8];
    assert(infix_to_postfix("1+2", small, 0) == INFIX_SYNTAX_ERROR);
    assert(infix_to_postfix("1+2", NULL, 4) == INFIX_SYNTAX_ERROR);
    assert(infix_to_postfix("12+3", small, 7) == INFIX_OK);     /* "12 3 +" */
    assert(strcmp(small, "12 3 +") == 0);
    assert(infix_to_postfix("12+3", small, 6) == INFIX_OUTPUT_TOO_SMALL);
    assert(small[0] == 0);              /* no partial result on failure */
    assert(infix_to_postfix("12 +", small, sizeof small) == INFIX_SYNTAX_ERROR);
    assert(small[0] == 0);

    /* STACK_MAX open parentheses fit on the operator stack; one more does not. */
    char deep[2 * (STACK_MAX + 1) + 2];
    for (int n = STACK_MAX; n <= STACK_MAX + 1; ++n) {
        size_t k = 0;
        for (int i = 0; i < n; ++i) deep[k++] = '(';
        deep[k++] = '1';
        for (int i = 0; i < n; ++i) deep[k++] = ')';
        deep[k] = '\0';
        expect(deep, n <= STACK_MAX ? INFIX_OK : INFIX_TOO_DEEP, "1");
    }

    /* Round trip through the postfix evaluator. */
    expect_value("(3 + 4) * 2", 14);
    expect_value("5 + (1 + 2) * 4 - 3", 14);
    expect_value("100 / (2 + 3) % 7", 6);
    expect_value("-7 / 2", -3);

    assert(strcmp(infix_status_str(INFIX_TOO_DEEP),
                  "expression nested too deeply for the stack") == 0);

    printf("Infix tests passed\n");
    return 0;
}
