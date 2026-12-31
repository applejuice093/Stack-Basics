/* stack.h - Fixed-capacity stack of ints backed by an array.
 *
 * All operations are O(1). Functions that can fail return a StackStatus
 * instead of printing, so callers decide how to handle errors.
 */
#ifndef STACK_H
#define STACK_H

#include <limits.h>
#include <stdbool.h>
#include <stddef.h>

/* Capacity of every stack. Override at compile time if you need a bigger
 * or smaller stack, e.g. `make CFLAGS="-std=c99 -O2 -DSTACK_MAX=1000"`. */
#ifndef STACK_MAX
#define STACK_MAX 100
#endif

#if STACK_MAX < 1
#error "STACK_MAX must be at least 1"
#endif

/* Stack.top is an int, so the capacity must be representable as one. */
#if STACK_MAX > INT_MAX
#error "STACK_MAX must not exceed INT_MAX"
#endif

typedef struct {
    int items[STACK_MAX];
    int top;           /* index of the top element, -1 when empty */
} Stack;

typedef enum {
    STACK_OK = 0,
    STACK_OVERFLOW,    /* push on a full stack */
    STACK_UNDERFLOW    /* pop/peek on an empty stack */
} StackStatus;

/* Every function takes a pointer to a Stack that must not be NULL; call
 * stack_init() once before any other operation. Functions that return a
 * value through `out` accept out == NULL to just discard the value, and
 * leave *out untouched when they fail. */
void        stack_init(Stack *s);
void        stack_clear(Stack *s);  /* remove every element */
bool        stack_is_empty(const Stack *s);
bool        stack_is_full(const Stack *s);
size_t      stack_size(const Stack *s);
StackStatus stack_push(Stack *s, int value);
StackStatus stack_pop(Stack *s, int *out);
StackStatus stack_peek(const Stack *s, int *out);

/* Read the element `depth` places below the top without removing it
 * (depth 0 is the top). Returns STACK_UNDERFLOW if depth >= stack_size(s),
 * so callers can walk the stack without touching its internals. */
StackStatus stack_get(const Stack *s, size_t depth, int *out);

/* Human-readable description of a status code, e.g. for error messages.
 * Never returns NULL; unknown values give "unknown stack status". */
const char *stack_status_str(StackStatus status);

#endif
