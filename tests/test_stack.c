/* test_stack.c - Unit tests for the array stack. Run with: make test */
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "../src/stack.h"

int main(void) {
    Stack s;
    int v = 0;
    stack_init(&s);

    /* Empty stack. */
    assert(stack_is_empty(&s));
    assert(stack_size(&s) == 0);
    assert(stack_pop(&s, &v) == STACK_UNDERFLOW);
    assert(stack_peek(&s, &v) == STACK_UNDERFLOW);

    /* LIFO order. */
    assert(stack_push(&s, 1) == STACK_OK);
    assert(stack_push(&s, 2) == STACK_OK);
    assert(stack_push(&s, 3) == STACK_OK);
    assert(stack_size(&s) == 3);
    assert(stack_peek(&s, &v) == STACK_OK && v == 3);
    assert(stack_size(&s) == 3);  /* peek must not remove */
    assert(stack_pop(&s, &v) == STACK_OK && v == 3);
    assert(stack_pop(&s, &v) == STACK_OK && v == 2);
    assert(stack_pop(&s, NULL) == STACK_OK);  /* discard */
    assert(stack_is_empty(&s));

    /* Indexed read from the top, with bounds checking. */
    assert(stack_get(&s, 0, &v) == STACK_UNDERFLOW);
    assert(stack_push(&s, 10) == STACK_OK);
    assert(stack_push(&s, 20) == STACK_OK);
    assert(stack_get(&s, 0, &v) == STACK_OK && v == 20);
    assert(stack_get(&s, 1, &v) == STACK_OK && v == 10);
    assert(stack_get(&s, 2, &v) == STACK_UNDERFLOW);
    assert(stack_size(&s) == 2);  /* get must not remove */
    assert(stack_pop(&s, NULL) == STACK_OK && stack_pop(&s, NULL) == STACK_OK);

    /* Fill to capacity, then overflow. */
    for (int i = 0; i < STACK_MAX; ++i) assert(stack_push(&s, i) == STACK_OK);
    assert(stack_is_full(&s));
    assert(stack_push(&s, 999) == STACK_OVERFLOW);
    assert(stack_peek(&s, &v) == STACK_OK && v == STACK_MAX - 1);

    /* Clearing a full stack makes it usable again from scratch. */
    stack_clear(&s);
    assert(stack_is_empty(&s) && !stack_is_full(&s));
    assert(stack_size(&s) == 0);
    assert(stack_pop(&s, &v) == STACK_UNDERFLOW);
    assert(stack_push(&s, 7) == STACK_OK);
    assert(stack_peek(&s, &v) == STACK_OK && v == 7);

    /* Pop everything off a full stack in LIFO order. */
    stack_clear(&s);
    for (int i = 0; i < STACK_MAX; ++i) assert(stack_push(&s, i) == STACK_OK);
    for (int i = STACK_MAX - 1; i >= 0; --i) {
        assert(stack_pop(&s, &v) == STACK_OK && v == i);
    }
    assert(stack_is_empty(&s));

    /* Status codes have readable descriptions, including unknown values. */
    assert(strcmp(stack_status_str(STACK_OK), "ok") == 0);
    assert(strstr(stack_status_str(STACK_OVERFLOW), "overflow") != NULL);
    assert(strstr(stack_status_str(STACK_UNDERFLOW), "underflow") != NULL);
    assert(strcmp(stack_status_str((StackStatus)42), "unknown stack status") == 0);

    printf("All tests passed\n");
    return 0;
}
