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

check "push then display" '1\n5\n1\n6\n4\n7\n' "Stack (top -> bottom): 6 5"
check "pop returns last pushed" '1\n5\n1\n6\n2\n7\n' "Popped 6"
check "peek on empty stack" '3\n7\n' "Stack is empty"
check "underflow is reported" '2\n7\n' "Stack underflow"
check "bad menu choice re-prompts" 'abc\n4\n7\n' "Please enter a number from 1 to 7"
check "out-of-range choice" '9\n7\n' "Invalid choice"
check "huge value is rejected" '1\n99999999999\n3\n4\n7\n' "Stack (top -> bottom): 3"
# Whitespace before and after a number should be treated the same way.
ws_out=$(awk 'BEGIN { printf "1\n42\f\n3\n7\n" }' | "$BIN" 2>&1)
if ! printf '%s' "$ws_out" | grep -qF "Top: 42"; then
    echo "FAIL: trailing form feed should be accepted as whitespace"
    fail=1
fi
# A final input line can fill the 63-byte buffer without ending in a newline.
last_out=$({ printf '1\n42'; awk 'BEGIN { for (i = 0; i < 61; i++) printf " " }'; } | "$BIN" 2>&1)
if printf '%s' "$last_out" | grep -qF "Please enter a whole number"; then
    echo "FAIL: 63-byte final line without a newline was rejected"
    fail=1
fi
long_out=$({ printf '1\n42'; awk 'BEGIN { for (i = 0; i < 62; i++) printf " " }'; printf '\n9\n4\n7\n'; } | "$BIN" 2>&1)
if ! printf '%s' "$long_out" | grep -qF "Stack (top -> bottom): 9"; then
    echo "FAIL: overlong line should be rejected and the next line retried"
    fail=1
fi
check "negative value accepted" '1\n-42\n3\n7\n' "Top: -42"
# Ask the demo for its capacity so the tests also pass when the program
# was built with a custom -DSTACK_MAX.
cap=$(printf '5\n7\n' | "$BIN" 2>/dev/null | sed -n 's/.*Size: 0 of \([0-9][0-9]*\).*/\1/p')
if [ -z "$cap" ]; then
    echo "FAIL: could not read the stack capacity from the demo"
    exit 1
fi
# STACK_MAX pushes fill the stack; the next one must report the overflow.
fill=$(awk -v cap="$cap" 'BEGIN { for (i = 0; i <= cap; i++) printf "1\\n%d\\n", i }')
check "overflow names the capacity" "${fill}7\n" "Stack overflow: cannot push $cap, the stack already holds $cap values"
check "size reports count and capacity" '1\n5\n1\n6\n5\n7\n' "Size: 2 of $cap"
check "clear empties the stack" '1\n5\n6\n4\n7\n' "Stack is empty"
check "EOF exits cleanly" '1\n7\n' "Choice:"
check "EOF at value prompt" '1\n' "Value:"

if ! "$BIN" --help </dev/null >/dev/null 2>&1; then
    echo "FAIL: --help should exit successfully"
    fail=1
fi
"$BIN" --unknown </dev/null >/dev/null 2>&1
status=$?
if [ "$status" -ne 2 ]; then
    echo "FAIL: unknown argument (exit $status, expected 2)"
    fail=1
fi

[ "$fail" -eq 0 ] && echo "Demo tests passed"
exit "$fail"
