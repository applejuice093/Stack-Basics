#!/bin/sh
# demo_test.sh - Drive the interactive demo with scripted input.
# Usage: tests/demo_test.sh [path/to/stack_demo]   (run by `make test`)
BIN=${1:-./build/stack_demo}
fail=0

# check <description> <input> <text expected in the output>
check() {
    out=$(printf "$2" | "$BIN" 2>&1)
    status=$?
    if [ "$status" -ne 0 ]; then
        echo "FAIL: $1 (exit status $status)"
        fail=1
    elif ! printf '%s' "$out" | grep -qF -- "$3"; then
        echo "FAIL: $1 (missing: $3)"
        fail=1
    fi
}

check "push then display" '1\n5\n1\n6\n4\n5\n' "Stack (top -> bottom): 6 5"
check "pop returns last pushed" '1\n5\n1\n6\n2\n5\n' "Popped 6"
check "peek on empty stack" '3\n5\n' "Stack is empty"
check "underflow is reported" '2\n5\n' "Stack underflow"
check "bad menu choice re-prompts" 'abc\n4\n5\n' "Please enter a number from 1 to 5"
check "out-of-range choice" '9\n5\n' "Invalid choice"
check "huge value is rejected" '1\n99999999999\n3\n4\n5\n' "Stack (top -> bottom): 3"
check "negative value accepted" '1\n-42\n3\n5\n' "Top: -42"
# STACK_MAX pushes fill the stack; the next one must report the overflow.
fill=$(awk 'BEGIN { for (i = 0; i <= 100; i++) printf "1\\n%d\\n", i }')
check "overflow names the capacity" "${fill}5\n" "Stack overflow: cannot push 100, the stack already holds 100 values"
check "EOF exits cleanly" '1\n5\n' "Choice:"
check "EOF at value prompt" '1\n' "Value:"

[ "$fail" -eq 0 ] && echo "Demo tests passed"
exit "$fail"
