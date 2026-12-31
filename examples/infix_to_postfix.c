/* infix_to_postfix.c - Third classic stack use case: turning infix
 * expressions like "(3 + 4) * 2" into postfix ("3 4 + 2 *").
 *
 * Algorithm (shunting-yard): read tokens left to right.
 *   - Numbers go straight to the output.
 *   - "(" is pushed on the operator stack.
 *   - ")" pops operators to the output until the matching "(".
 *   - An operator first pops every operator of higher or equal precedence
 *     (all operators here are left-associative), then is pushed.
 *   - At the end, the remaining operators are popped to the output.
 * Operators are stored in the int stack as their character codes.
 *
 * Build: make example   Run: ./build/infix_to_postfix "(3 + 4) * 2"
 * Pipe into the evaluator:
 *   ./build/postfix_eval "$(./build/infix_to_postfix '(3 + 4) * 2')"
 * Exit status: 0 success, 1 conversion error, 2 usage error.
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../src/stack.h"
#include "infix_to_postfix.h"

static int is_operator(int c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '%';
}

static int precedence(int op) {
    return (op == '*' || op == '/' || op == '%') ? 2 : 1;
}

/* Appends a token to out, separated from the previous one by a space. */
static InfixStatus emit(char *out, size_t out_size, size_t *len,
                        const char *tok, size_t tok_len) {
    size_t sep = *len > 0 ? 1 : 0;
    if (*len + sep + tok_len + 1 > out_size) return INFIX_OUTPUT_TOO_SMALL;
    if (sep) out[(*len)++] = ' ';
    memcpy(out + *len, tok, tok_len);
    *len += tok_len;
    out[*len] = '\0';
    return INFIX_OK;
}

static InfixStatus emit_op(char *out, size_t out_size, size_t *len, int op) {
    char c = (char)op;
    return emit(out, out_size, len, &c, 1);
}

static InfixStatus convert(const char *infix, char *out, size_t out_size) {
    if (!infix || !out || out_size == 0) return INFIX_SYNTAX_ERROR;

    Stack ops;
    stack_init(&ops);
    size_t len = 0;
    out[0] = '\0';
    int expect_operand = 1;  /* 1 at the start, after "(" and after operators */
    const char *p = infix;
    InfixStatus st;
    int top;

    for (;;) {
        while (isspace((unsigned char)*p)) ++p;
        if (*p == '\0') break;
        int c = (unsigned char)*p;

        /* A number, possibly with a minus sign written right before it. */
        if (isdigit(c) || (c == '-' && expect_operand && isdigit((unsigned char)p[1]))) {
            if (!expect_operand) return INFIX_SYNTAX_ERROR;  /* "1 2" */
            const char *start = p++;
            while (isdigit((unsigned char)*p)) ++p;
            st = emit(out, out_size, &len, start, (size_t)(p - start));
            if (st != INFIX_OK) return st;
            expect_operand = 0;
            continue;
        }

        if (c == '(') {
            if (!expect_operand) return INFIX_SYNTAX_ERROR;  /* "2(3)" */
            if (stack_push(&ops, c) != STACK_OK) return INFIX_TOO_DEEP;
        } else if (c == ')') {
            if (expect_operand) return INFIX_SYNTAX_ERROR;   /* "()" or "(1+)" */
            for (;;) {
                if (stack_pop(&ops, &top) != STACK_OK)
                    return INFIX_SYNTAX_ERROR;               /* no matching "(" */
                if (top == '(') break;
                if ((st = emit_op(out, out_size, &len, top)) != INFIX_OK) return st;
            }
        } else if (is_operator(c)) {
            if (expect_operand) return INFIX_SYNTAX_ERROR;   /* "+1" or "1 * / 2" */
            while (stack_peek(&ops, &top) == STACK_OK && top != '(' &&
                   precedence(top) >= precedence(c)) {
                stack_pop(&ops, NULL);
                if ((st = emit_op(out, out_size, &len, top)) != INFIX_OK) return st;
            }
            if (stack_push(&ops, c) != STACK_OK) return INFIX_TOO_DEEP;
            expect_operand = 1;
        } else {
            return INFIX_SYNTAX_ERROR;                       /* e.g. "^" or "x" */
        }
        ++p;
    }

    if (expect_operand) return INFIX_SYNTAX_ERROR;  /* empty or trailing operator */
    while (stack_pop(&ops, &top) == STACK_OK) {
        if (top == '(') return INFIX_SYNTAX_ERROR;  /* unclosed "(" */
        if ((st = emit_op(out, out_size, &len, top)) != INFIX_OK) return st;
    }
    return INFIX_OK;
}

InfixStatus infix_to_postfix(const char *infix, char *out, size_t out_size) {
    InfixStatus st = convert(infix, out, out_size);
    if (st != INFIX_OK && out && out_size > 0) out[0] = 0;
    return st;
}

const char *infix_status_str(InfixStatus status) {
    switch (status) {
    case INFIX_OK:               return "ok";
    case INFIX_SYNTAX_ERROR:     return "syntax error";
    case INFIX_TOO_DEEP:         return "expression nested too deeply for the stack";
    case INFIX_OUTPUT_TOO_SMALL: return "output buffer too small";
    }
    return "unknown error";
}

#ifndef NO_MAIN
#include "cli_input.h"
int main(int argc, char **argv) {
    if (argc == 2 && (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0)) {
        puts("Converts an infix arithmetic expression to postfix notation.");
        puts("Pass the expression as one quoted argument, or use - to read stdin.");
        return 0;
    }
    if (argc != 2) {
        fprintf(stderr, "usage: %s \"infix expression\"   e.g. \"(3 + 4) * 2\"\n",
                argv[0]);
        return 2;
    }
    char *owned;
    char *input = cli_expression(argv[1], &owned);
    if (!input) return 1;
    size_t size = 2 * strlen(input) + 1;  /* always enough, see the header */
    char *out = malloc(size);
    if (!out) {
        free(owned);
        fprintf(stderr, "error: out of memory\n");
        return 1;
    }
    InfixStatus st = infix_to_postfix(input, out, size);
    free(owned);
    if (st != INFIX_OK) {
        fprintf(stderr, "error: %s\n", infix_status_str(st));
        free(out);
        return 1;
    }
    printf("%s\n", out);
    free(out);
    if (fflush(stdout) == EOF || ferror(stdout)) {
        fprintf(stderr, "error: could not write output\n");
        return 1;
    }
    return 0;
}
#endif
