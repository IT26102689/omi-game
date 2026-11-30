#!/bin/bash
# Compiles and runs the self-check tests. Usage:  ./run_tests.sh
# Start with Day 1; a test only passes after you implement its functions.
cd "$(dirname "$0")"
pass=0; fail=0
for t in 1 2 3 4; do
  case $t in
    1) srcs="card.c";;
    2) srcs="card.c game.c";;
    3) srcs="card.c game.c player.c";;
    4) srcs="card.c game.c player.c filehandler.c";;
  esac
  echo "=== Day $t ==="
  if gcc -Wall -I. tests/test_day$t.c $srcs -o tests/t$t 2> tests/err$t.txt; then
    if ./tests/t$t; then pass=$((pass+1)); else fail=$((fail+1)); echo "FAILED: read the assert line above"; fi
  else
    echo "Compile error:"; head -15 tests/err$t.txt; fail=$((fail+1))
  fi
done
echo "Passed: $pass   Failed: $fail"
