#!/bin/sh
# Compiles the main program and the four stages, runs every input in tests/cases
# and compares the output with tests/expected.   Run:  sh tests/run_tests.sh
cd "$(dirname "$0")" || exit 1
rm -rf build
mkdir build
pass=0
fail=0
gcc -Wall ../student_grading.c -o build/main || exit 1
for n in 1 2 3 4; do gcc -Wall ../stages/stage${n}_*.c -o build/stage$n || exit 1; done
cd build || exit 1
for input in ../cases/*.in; do
    name=$(basename "$input" .in)
    cp ../../students.txt students.txt        # start with the sample file,
    if [ -f "../cases/$name.txt" ]; then      # or with the file made for this test
        cp "../cases/$name.txt" students.txt
    fi
    "./${name%%_*}" < "$input" > "$name.out"
    if diff --strip-trailing-cr "../expected/$name.out" "$name.out" > /dev/null; then
        pass=$((pass + 1)); echo "PASS  $name"
    else
        fail=$((fail + 1)); echo "FAIL  $name"
    fi
done
echo "$pass passed, $fail failed"
[ "$fail" -eq 0 ]
