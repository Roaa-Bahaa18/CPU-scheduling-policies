#!/bin/bash
pass=0; fail=0; failed=();

for input in testcases/*-input.txt; do
    expected="${input/-input/-output}"
    name=$(basename "$input" -input.txt)

    if ./lab6 < "$input" 2>/dev/null | diff -q "$expected" - > /dev/null; then
        pass=$((pass + 1))
    else
        fail=$((fail + 1))
        failed+=("$name")
    fi
done

echo "Passed: $pass   Failed: $fail"
if [ $fail -gt 0 ]; then
    echo "Failing cases: ${failed[*]}"
    exit 1
fi