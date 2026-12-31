#!/bin/sh
# stdin_cli_test.sh - Passing '-' reads the expression from standard input.
# Usage: tests/stdin_cli_test.sh <balanced_brackets> <postfix_eval> <infix_to_postfix>
fail=0

# check <description> <program> <stdin text> <expected exit> <expected stdout>
check() {
    out=$(printf '%s' "$3" | "$2" - 2>/dev/null)
    status=$(printf '%s' "$3" | (
        "$2" - >/dev/null 2>&1
        printf '%s' "$?"
    ))
    if [ "$status" -ne "$4" ] || [ "$out" != "$5" ]; then
        echo "FAIL: $1 (exit $status, stdout '$out'; expected $4, '$5')"
        fail=1
    fi
}

check "brackets from stdin" "$1" "{[()]}" 0 "balanced"
check "unbalanced brackets" "$1" "(]" 1 "not balanced"
check "postfix from stdin" "$2" "3 4 + 2 *" 0 "14"
check "empty postfix" "$2" "" 1 ""
check "infix from stdin" "$3" "(3 + 4) * 2" 0 "3 4 + 2 *"
check "bad infix" "$3" "1 +" 1 ""

# More than the initial 256-byte buffer.
long=$(awk 'BEGIN { for (i = 0; i < 600; i++) printf " "; printf "()" }')
check "long stdin input" "$1" "$long" 0 "balanced"

piped=$("$3" '8 / (1 + 3)' | "$2" -)
if [ "$piped" != "2" ]; then
    echo "FAIL: pipe between examples (got '$piped')"
    fail=1
fi

for bin in "$1" "$2" "$3"; do
    if help=$("$bin" --help </dev/null 2>&1) && printf '%s' "$help" | grep -qF "read stdin"; then
        :
    else
        echo "FAIL: $bin --help"
        fail=1
    fi
done

[ "$fail" -eq 0 ] && echo "Stdin CLI tests passed"
exit "$fail"
