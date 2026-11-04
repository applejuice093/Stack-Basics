/* balanced_brackets.h - Bracket nesting checker built on the stack. */
#ifndef BALANCED_BRACKETS_H
#define BALANCED_BRACKETS_H

/* Returns 1 if every (, [ and { in `text` is closed in the right order,
 * 0 otherwise. Characters other than brackets are ignored. */
int is_balanced(const char *text);

#endif
