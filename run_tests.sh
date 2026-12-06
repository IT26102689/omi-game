#!/bin/bash

cd "$(dirname "$0")" || exit 1

pass=0
fail=0

srcs="card.c game.c player.c filehandler.c logger.c"

for t in 1 2 3 4; do
    echo "=== Day $t ==="

    if gcc -Wall -I. tests/test_day$t.c $srcs -o tests/t$t; then
        if ./tests/t$t; then
            pass=$((pass+1))
        else
            fail=$((fail+1))
        fi
    else
        echo "Compile error"
        fail=$((fail+1))
    fi
done

echo "Passed: $pass  Failed: $fail"

exit "$((fail != 0))"
