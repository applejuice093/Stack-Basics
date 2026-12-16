#!/bin/sh
# postfix_cli_test.sh - Check the output and exit codes of the postfix_eval example.
# Usage: tests/postfix_cli_test.sh [path/to/postfix_eval]   (run by `make test`)
BIN=${1:-./build/postfix_eval}
fail=0

# expect <exit code> <expected stdout or "-" to skip> <description> [args...]
expect() {
    want=$1; want_out=$2; desc=$3; shift 3
    out=$("$BIN" "$@" 2>/dev/null)
    got=$?
    if [ "$got" -ne "$want" ]; then
        echo "FAIL: $desc (exit $got, expected $want)"
        fail=1
    elif [ "$want_out" != "-" ] && [ "$out" != "$want_out" ]; then
        echo "FAIL: $desc (printed '$out', expected '$want_out')"
        fail=1
    fi
}

expect 0 14 "evaluates an expression" "3 4 + 2 *"
expect 0 -15 "handles negative numbers" "-5 3 *"
expect 1 - "reports a syntax error" "1 +"
expect 1 - "reports division by zero" "1 0 /"
expect 2 - "missing argument"
expect 2 - "too many arguments" "1" "2"

# Error messages go to stderr, not stdout.
err=$("$BIN" "1 0 /" 2>&1 >/dev/null)
if [ "$err" != "error: division by zero" ]; then
    echo "FAIL: error message on stderr (got '$err')"
    fail=1
fi

[ "$fail" -eq 0 ] && echo "Postfix CLI tests passed"
exit "$fail"
