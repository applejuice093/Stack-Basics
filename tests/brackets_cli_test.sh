#!/bin/sh
# brackets_cli_test.sh - Check the exit codes of the balanced_brackets example.
# Usage: tests/brackets_cli_test.sh [path/to/balanced_brackets]
BIN=${1:-./build/balanced_brackets}
fail=0

expect() {
    want=$1; desc=$2; shift 2
    "$BIN" "$@" >/dev/null 2>&1
    got=$?
    if [ "$got" -ne "$want" ]; then
        echo "FAIL: $desc (exit $got, expected $want)"
        fail=1
    fi
}

deep=$(awk 'BEGIN { for (i = 0; i < 101; i++) printf "("; for (i = 0; i < 101; i++) printf ")" }')

expect 0 "balanced input" "{[()]}"
expect 1 "unbalanced input" "(]"
expect 2 "missing argument"
expect 2 "too many arguments" "()" "()"
expect 3 "nesting deeper than STACK_MAX" "$deep"

[ "$fail" -eq 0 ] && echo "Bracket CLI tests passed"
exit "$fail"
