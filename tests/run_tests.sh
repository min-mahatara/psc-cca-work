#!/bin/sh
# Compiles V1 to V5, runs every file in tests/cases and compares the output
# with tests/expected. Run it from any folder:  sh tests/run_tests.sh
cd "$(dirname "$0")" || exit 1
CC=${CC:-gcc}
mkdir -p build
pass=0
fail=0

for source in ../src/v*.c; do
    version=$(basename "$source" | cut -d_ -f1)
    $CC -Wall -Wextra -std=c11 "$source" -o "build/$version" || exit 1
done

for input in cases/*.in; do
    name=$(basename "$input" .in)
    version=${name%%_*}
    "./build/$version" < "$input" > "build/$name.out"
    if diff --strip-trailing-cr "expected/$name.out" "build/$name.out" > /dev/null; then
        pass=$((pass + 1))
        echo "PASS  $name"
    else
        fail=$((fail + 1))
        echo "FAIL  $name"
    fi
done

echo "$pass passed, $fail failed"
[ "$fail" -eq 0 ]
