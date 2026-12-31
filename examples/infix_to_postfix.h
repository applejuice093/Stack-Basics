/* infix_to_postfix.h - Convert ordinary (infix) arithmetic to postfix (RPN)
 * with the stack, using Dijkstra's shunting-yard algorithm. */
#ifndef INFIX_TO_POSTFIX_H
#define INFIX_TO_POSTFIX_H

#include <stddef.h>

typedef enum {
    INFIX_OK = 0,
    INFIX_SYNTAX_ERROR,      /* bad character, misplaced operator/number or
                                unbalanced parentheses */
    INFIX_TOO_DEEP,          /* more than STACK_MAX pending operators/parens */
    INFIX_OUTPUT_TOO_SMALL   /* result does not fit in out_size bytes */
} InfixStatus;

/* Converts an infix expression such as "(3 + 4) * 2" into a
 * space-separated postfix string ("3 4 + 2 *") that postfix_eval() accepts.
 *
 * Supports non-negative integers, a minus sign written directly before a
 * number ("-5", "3 * -2"), the operators + - * / % (* / % bind tighter than
 * + -, all left-associative) and parentheses. Whitespace is optional.
 *
 * `out` must point to `out_size` bytes; 2 * strlen(infix) + 1 is always
 * enough. On failure `out` is set to an empty string when it is a usable buffer. */
InfixStatus infix_to_postfix(const char *infix, char *out, size_t out_size);

/* Short human-readable description of a status code. */
const char *infix_status_str(InfixStatus status);

#endif
