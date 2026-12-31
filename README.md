# Stack-Basics

A small, well-tested stack (LIFO) of integers implemented in C on top of a
fixed-size array, plus an interactive demo and three practical examples
(bracket matching, infix-to-postfix conversion and postfix expression
evaluation).

## What is a stack?

A stack stores items so that the **last item pushed is the first one popped**
(Last In, First Out). Think of a pile of plates. It is used for undo
history, function calls, expression parsing and depth-first search.

| Operation  | What it does                         | Cost |
|------------|--------------------------------------|------|
| `push`     | add an item on top                   | O(1) |
| `pop`      | remove and return the top item       | O(1) |
| `peek`     | read the top item without removing   | O(1) |
| `get`      | read the item N places below the top | O(1) |
| `clear`    | remove every item                    | O(1) |
| `is_empty` / `is_full` / `size` | query state     | O(1) |

## Project structure

```text
├── src/stack.h, src/stack.c        # the stack itself
├── src/main.c                      # interactive menu demo
├── examples/balanced_brackets.c/.h # checks (), [] and {} nesting
├── examples/postfix_eval.c/.h      # evaluates postfix (RPN) expressions
├── examples/infix_to_postfix.c/.h  # converts "(3 + 4) * 2" to "3 4 + 2 *"
├── tests/                          # unit + script tests (make test)
├── Makefile
└── CMakeLists.txt                  # alternative build (MSVC, IDEs, ctest)
```

## Build and run

Requires a C99 compiler (gcc or clang) and `make`.

```bash
make                     # builds build/stack_demo
./build/stack_demo       # interactive menu: push, pop, peek, display, size, clear
make example
./build/balanced_brackets "{[()]}"   # -> balanced
./build/postfix_eval "3 4 + 2 *"     # -> 14
./build/infix_to_postfix "(3 + 4) * 2"   # -> 3 4 + 2 *
./build/postfix_eval "$(./build/infix_to_postfix '(3 + 4) * 2')"   # -> 14
make test                # unit tests + scripted demo/CLI tests
make sanitize            # all tests under AddressSanitizer + UBSan
```

The demo reads whole lines, so typing something that is not a number (or a
number outside the `int` range) just asks again; press Ctrl-D (Ctrl-Z then
Enter on Windows) or choose 7 to quit.

`balanced_brackets` exits with `0` (balanced), `1` (not balanced), `2`
(usage error) or `3` (brackets nested deeper than `STACK_MAX`, which the
fixed-size stack cannot check).

`postfix_eval` evaluates a postfix (Reverse Polish) expression, where each
operator comes after its two operands: `3 4 + 2 *` means `(3 + 4) * 2`.
Numbers are pushed; an operator pops the right operand, then the left one,
and pushes the result. It supports `+ - * / %` on `int`s and exits with `0`
(result printed), `1` (syntax error, division by zero, integer overflow or
more than `STACK_MAX` pending operands; the reason goes to stderr) or `2`
(usage error).

`infix_to_postfix` turns everyday arithmetic into postfix with Dijkstra's
**shunting-yard** algorithm, a third classic stack use case. Numbers go
straight to the output; operators wait on the stack until an operator of
lower precedence (or a closing parenthesis) pushes them out, so
`3 + 4 * 2` becomes `3 4 2 * +`. It supports integers, a minus sign written
directly before a number (`-5`, `3 * -2`), `+ - * / %` (`* / %` bind tighter,
all left-associative) and parentheses. It exits with `0` (postfix printed),
`1` (syntax error such as `1 +` or `(1 + 2`, or nesting deeper than
`STACK_MAX`) or `2` (usage error). Its output is valid input for
`postfix_eval`, so the two together form a tiny calculator.

To connect the two calculators through a pipe, pass `-` to read the
expression from standard input:

```bash
./build/infix_to_postfix "(3 + 4) * 2" | ./build/postfix_eval -
```

Each program accepts `--help` (or `-h`) to print its usage.

With CMake (also works with Visual Studio / MSVC):

```bash
cmake -S . -B build-cmake
cmake --build build-cmake
ctest --test-dir build-cmake --output-on-failure
```

Without make:

```bash
gcc -std=c99 -Wall src/stack.c src/main.c -o stack_demo
```

## Using the stack in your own code

```c
#include <stdio.h>
#include <stddef.h>

#include "stack.h"

Stack s;
int top;
stack_init(&s);
stack_push(&s, 42);
if (stack_pop(&s, &top) == STACK_OK) {
    /* top == 42 */
}

/* Walk the stack from top to bottom without changing it. */
for (size_t i = 0; stack_get(&s, i, &top) == STACK_OK; ++i) {
    printf("%d\n", top);
}
```

Every operation that can fail returns `STACK_OK`, `STACK_OVERFLOW` (push on a
full stack) or `STACK_UNDERFLOW` (pop/peek on an empty stack, or `get` past
the bottom) instead of printing or exiting, so the caller decides how to
react. `stack_status_str(status)` turns a status into a readable message:

```c
StackStatus st = stack_push(&s, 7);
if (st != STACK_OK) fprintf(stderr, "push failed: %s\n", stack_status_str(st));
```

## Capacity

Every `Stack` holds at most `STACK_MAX` ints (default 100), set in
`src/stack.h`. Override it at compile time without editing the header:

```bash
make clean && make test CFLAGS="-std=c99 -Wall -O2 -DSTACK_MAX=1000"
```

Or, with CMake:

```bash
cmake -S . -B build-cmake -DSTACK_CAPACITY=1000
cmake --build build-cmake
```

Stack instances are commonly stored as local variables, so avoid extremely
large capacities that could exhaust the program's call stack.

## License

MIT, see [LICENSE](LICENSE).
