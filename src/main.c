/* main.c - Interactive menu to try out the stack. */
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "stack.h"

typedef enum { READ_OK, READ_INVALID, READ_EOF } ReadResult;

/* Read one line from stdin and parse it as an int.
 *
 * Unlike scanf("%d"), this never leaves junk in the input buffer, reports
 * text such as "abc" or "12x" as invalid instead of failing, and rejects
 * numbers outside the int range (scanf has undefined behaviour there). */
static ReadResult read_int(int *out) {
    char line[64];
    if (!fgets(line, sizeof line, stdin)) return READ_EOF;

    if (!strchr(line, '\n') && !feof(stdin)) {
        int c = getchar();
        if (ferror(stdin)) return READ_INVALID;
        if (c != EOF && c != '\n') {
            /* Line too long for the buffer: discard the rest of it. */
            while ((c = getchar()) != '\n' && c != EOF) {}
            return READ_INVALID;
        }
        /* Otherwise the line exactly filled the buffer and then ended. */
    }

    char *end;
    errno = 0;
    long v = strtol(line, &end, 10);
    if (end == line) return READ_INVALID;              /* no digits */
    /* strtol accepts all leading whitespace; accept the same set afterwards. */
    while (isspace((unsigned char)*end)) ++end;
    if (*end != '\0') return READ_INVALID;             /* trailing junk */
    if (errno == ERANGE || v < INT_MIN || v > INT_MAX) return READ_INVALID;
    *out = (int)v;
    return READ_OK;
}

static void print_stack(const Stack *s) {
    if (stack_is_empty(s)) { printf("Stack is empty\n"); return; }
    printf("Stack (top -> bottom):");
    int v;
    for (size_t depth = 0; stack_get(s, depth, &v) == STACK_OK; ++depth) {
        printf(" %d", v);
    }
    printf("\n");
}

int main(int argc, char **argv) {
    if (argc > 1) {
        const char *name = argv[0] ? argv[0] : "stack_demo";
        if (argc == 2 && (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0)) {
            printf("usage: %s\n"
                   "Interactive stack demo (capacity %d). Enter menu numbers 1-7.\n",
                   name, STACK_MAX);
            return 0;
        }
        fprintf(stderr, "usage: %s [--help]\n", name);
        return 2;
    }
    Stack s;
    stack_init(&s);
    int choice, value;

    for (;;) {
        printf("\n1. Push  2. Pop  3. Peek  4. Display  5. Size  6. Clear  7. Exit\nChoice: ");
        ReadResult r = read_int(&choice);
        if (r == READ_EOF) break;
        if (r == READ_INVALID) {
            printf("Please enter a number from 1 to 7\n");
            continue;
        }

        switch (choice) {
        case 1:
            for (;;) {
                printf("Value: ");
                r = read_int(&value);
                if (r != READ_INVALID) break;
                printf("Please enter a whole number between %d and %d\n",
                       INT_MIN, INT_MAX);
            }
            if (r == READ_EOF) { printf("\n"); return 0; }
            if (stack_push(&s, value) == STACK_OVERFLOW)
                printf("Stack overflow: cannot push %d, the stack already holds %d values\n",
                       value, STACK_MAX);
            break;
        case 2:
            if (stack_pop(&s, &value) == STACK_UNDERFLOW) printf("Stack underflow\n");
            else printf("Popped %d\n", value);
            break;
        case 3:
            if (stack_peek(&s, &value) == STACK_UNDERFLOW) printf("Stack is empty\n");
            else printf("Top: %d\n", value);
            break;
        case 4:
            print_stack(&s);
            break;
        case 5:
            printf("Size: %zu of %d\n", stack_size(&s), STACK_MAX);
            break;
        case 6:
            stack_clear(&s);
            printf("Stack cleared\n");
            break;
        case 7:
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
    printf("\n");
    return 0;
}
