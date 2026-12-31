#!/bin/sh
# infix_cli_test.sh - Check the output and exit codes of the infix_to_postfix
# example, and that its output can be fed straight into postfix_eval.
# Usage: tests/infix_cli_test.sh [path/to/infix_to_postfix] [path/to/postfix_eval]
BIN=${1:-./build/infix_to_postfix}
EVAL=${2:-./build/postfix_eval}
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

expect 0 "3 4 + 2 *" "converts an expression" "(3 + 4) * 2"
expect 0 "3 4 2 * +" "respects precedence" "3 + 4 * 2"
expect 0 "-5 3 *" "handles negative numbers" "-5 * 3"
expect 1 - "reports a syntax error" "1 +"
expect 1 - "reports unbalanced parentheses" "(1 + 2"
expect 2 - "missing argument"
expect 2 - "too many arguments" "1" "2"

# Error messages go to stderr, not stdout.
err=$("$BIN" "(1" 2>&1 >/dev/null)
if [ "$err" != "error: syntax error" ]; then
    echo "FAIL: error message on stderr (got '$err')"
    fail=1
fi

# The output is valid input for the postfix evaluator.
if [ -x "$EVAL" ]; then
    result=$("$EVAL" "$("$BIN" "5 + (1 + 2) * 4 - 3")")
    if [ "$result" != "14" ]; then
        echo "FAIL: pipeline into postfix_eval (got '$result', expected 14)"
        fail=1
    fi
elif [ "$#" -ge 2 ]; then
    # An explicitly requested evaluator must exist; do not silently skip.
    echo "FAIL: evaluator '$EVAL' is not executable"
    fail=1
fi

[ "$fail" -eq 0 ] && echo "Infix CLI tests passed"
exit "$fail"
