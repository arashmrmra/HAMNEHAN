
#!/bin/sh
# End-to-end integration tests for the HAMNEHAN executable.
#
# Usage:
#   sh tests/integration_test.sh [path-to-hamnehan]
#
# Timeout:
#   HAMNEHAN_TEST_TIMEOUT=5
#   0 disables timeout.

set -u

BIN=${1:-./hamnehan}
failures=0
TIMEOUT=${HAMNEHAN_TEST_TIMEOUT:-5}

case $TIMEOUT in
    ''|*[!0-9]*) TIMEOUT=5 ;;
esac

if ! command -v timeout >/dev/null 2>&1; then
    if [ "$TIMEOUT" -gt 0 ]; then
        echo "WARN: timeout not found; running without timeout"
    fi
    TIMEOUT=0
fi

# Run the program with the supplied input.
run() {
    if [ "$TIMEOUT" -gt 0 ]; then
        printf '%s' "$1" | timeout "$TIMEOUT" "$BIN"
    else
        printf '%s' "$1" | "$BIN"
    fi
}

# Check whether output contains an expected string.
check_contains() {
    name=$1
    input=$2
    expected=$3

    out=$(run "$input")
    status=$?

    if [ "$status" -eq 124 ]; then
        echo "FAIL $name: binary timed out"
        failures=$((failures + 1))
    elif [ "$status" -ne 0 ]; then
        echo "FAIL $name: exit status $status"
        failures=$((failures + 1))
    else
        case $out in
            *"$expected"*)
                echo "PASS $name"
                ;;
            *)
                echo "FAIL $name: expected: $expected"
                echo "--- output ---"
                echo "$out"
                echo "--- end ---"
                failures=$((failures + 1))
                ;;
        esac
    fi
}

# Check whether output does not contain a forbidden string.
check_not_contains() {
    name=$1
    input=$2
    forbidden=$3

    out=$(run "$input")
    status=$?

    if [ "$status" -eq 124 ]; then
        echo "FAIL $name: binary timed out"
        failures=$((failures + 1))
    elif [ "$status" -ne 0 ]; then
        echo "FAIL $name: exit status $status"
        failures=$((failures + 1))
    else
        case $out in
            *"$forbidden"*)
                echo "FAIL $name: unexpected output: $forbidden"
                echo "--- output ---"
                echo "$out"
                echo "--- end ---"
                failures=$((failures + 1))
                ;;
            *)
                echo "PASS $name"
                ;;
        esac
    fi
}

# Verify executable.
if [ ! -x "$BIN" ]; then
    echo "FAIL: $BIN is not executable"
    exit 1
fi

# --------------------------------------------------
# Basic command tests
# --------------------------------------------------

check_contains "banner" \
    'exit
' \
    'HAMNEHAN v'

check_contains "echo" \
    'echo hello world
exit
' \
    'hello world'

check_contains "version" \
    'version
exit
' \
    'HAMNEHAN v0.3.2-alpha.1'

check_contains "help" \
    'help
exit
' \
    'Available commands:'

check_contains "cowsay" \
    'cowsay hello big world
exit
' \
    '(oo)  hello big world'

check_contains "cowsay-frame" \
    'cowsay moo
exit
' \
    '(__) /'

check_contains "cowsay-no-args" \
    'cowsay
exit
' \
    '(oo)  '

check_contains "unknown-command" \
    'nosuchcmd
exit
' \
    'Unknown command: nosuchcmd'

check_contains "eof-exits" \
    'echo via-eof
' \
    'via-eof'

check_contains "prompt" \
    'exit
' \
    '; '

check_not_contains "exit-stops" \
    'exit
echo never-should-print
' \
    'never-should-print'

# --------------------------------------------------
# Final report
# --------------------------------------------------

if [ "$failures" -ne 0 ]; then
    echo
    echo "integration_test: $failures failure(s)"
    exit 1
fi

echo
echo "integration_test: all checks passed"

exit 0
