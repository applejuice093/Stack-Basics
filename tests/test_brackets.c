/* test_brackets.c - Tests for the balanced-brackets example. */
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "../examples/balanced_brackets.h"
#include "../src/stack.h"

int main(void) {
    assert(is_balanced("") == BRACKETS_BALANCED);
    assert(is_balanced("a + (b * [c - {d}])") == BRACKETS_BALANCED);
    assert(is_balanced("(]") == BRACKETS_UNBALANCED);
    assert(is_balanced("(()") == BRACKETS_UNBALANCED);
    assert(is_balanced("())") == BRACKETS_UNBALANCED);
    assert(is_balanced(NULL) == BRACKETS_ERROR);

    /* Nesting exactly STACK_MAX deep still fits; one more is reported as an
     * error instead of (wrongly) "not balanced". */
    char deep[2 * (STACK_MAX + 1) + 1];
    for (size_t depth = STACK_MAX; depth <= STACK_MAX + 1; ++depth) {
        memset(deep, '(', depth);
        memset(deep + depth, ')', depth);
        deep[2 * depth] = '\0';
        assert(is_balanced(deep) ==
               (depth <= STACK_MAX ? BRACKETS_BALANCED : BRACKETS_ERROR));
    }

    printf("Bracket tests passed\n");
    return 0;
}
