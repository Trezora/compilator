#!/bin/sh
# Compiles every tests/*.c with clang and with compilator,
# runs both programs, and compares their exit codes.

pass=0
fail=0
mkdir -p build/tests

for file in tests/*.c
do
    clang -w "$file" -o build/tests/expected
    build/tests/expected
    want=$?

    if ./build/compilator "$file" > build/tests/out.s && clang build/tests/out.s -o build/tests/out
    then
        build/tests/out
        got=$?
    else
        got="did not compile"
    fi

    if [ "$got" = "$want" ]
    then
        echo "PASS $file ($got)"
        pass=$((pass + 1))
    else
        echo "FAIL $file: expected $want, got $got"
        fail=$((fail + 1))
    fi
done

echo "$pass passed, $fail failed"
[ "$fail" -eq 0 ]
