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

# Discover the compiled capacity from the overflow message instead of
# assuming the default of 100.
limit=1
capacity=
while [ "$limit" -le 65536 ]; do
    deep=$(awk -v n="$limit" 'BEGIN { for (i = 0; i < n; i++) printf "(" }')
    err=$("$BIN" "$deep" 2>&1 >/dev/null)
    status=$?
    if [ "$status" -eq 3 ]; then
        capacity=$(printf '%s' "$err" | sed -n 's/.*deeper than \([0-9][0-9]*\) levels.*/\1/p')
        break
    fi
    [ "$status" -eq 1 ] || break
    limit=$((limit * 2))
done
if [ -z "$capacity" ]; then
    echo "FAIL: could not determine the bracket nesting capacity"
    exit 1
fi
fits=$(awk -v n="$capacity" 'BEGIN { for (i = 0; i < n; i++) printf "("; for (i = 0; i < n; i++) printf ")" }')
deep=$(awk -v n="$((capacity + 1))" 'BEGIN { for (i = 0; i < n; i++) printf "("; for (i = 0; i < n; i++) printf ")" }')

expect 0 "balanced input" "{[()]}"
expect 1 "unbalanced input" "(]"
expect 2 "missing argument"
expect 2 "too many arguments" "()" "()"
expect 0 "nesting exactly as deep as STACK_MAX" "$fits"
expect 3 "nesting deeper than STACK_MAX" "$deep"

[ "$fail" -eq 0 ] && echo "Bracket CLI tests passed"
exit "$fail"
