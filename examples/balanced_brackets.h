/* balanced_brackets.h - Bracket nesting checker built on the stack. */
#ifndef BALANCED_BRACKETS_H
#define BALANCED_BRACKETS_H

enum {
    BRACKETS_UNBALANCED = 0,
    BRACKETS_BALANCED = 1,
    /* Nesting deeper than STACK_MAX, or text == NULL: the answer cannot be
     * determined with the fixed-size stack. */
    BRACKETS_ERROR = -1
};

/* Returns BRACKETS_BALANCED if every (, [ and { in `text` is closed in the
 * right order, BRACKETS_UNBALANCED if not, and BRACKETS_ERROR if the input
 * is NULL or nested too deeply to check. Other characters are ignored. */
int is_balanced(const char *text);

#endif
