/* postfix_eval.h - Evaluate postfix (Reverse Polish) expressions with the stack. */
#ifndef POSTFIX_EVAL_H
#define POSTFIX_EVAL_H

typedef enum {
    POSTFIX_OK = 0,
    POSTFIX_SYNTAX_ERROR,     /* bad token, missing operand or leftover values */
    POSTFIX_DIVIDE_BY_ZERO,   /* "/" or "%" with a zero right-hand operand */
    POSTFIX_INT_OVERFLOW,     /* a number or result does not fit in an int */
    POSTFIX_TOO_DEEP          /* more than STACK_MAX operands waiting at once */
} PostfixStatus;

/* Evaluates a whitespace-separated postfix expression such as "3 4 + 2 *"
 * (= 14) and stores the result in *result. Supports integers (optionally
 * negative, e.g. "-5") and the operators + - * / %. Division truncates
 * towards zero like C. *result is only written on POSTFIX_OK. */
PostfixStatus postfix_eval(const char *expr, int *result);

/* Short human-readable description of a status code. */
const char *postfix_status_str(PostfixStatus status);

#endif
