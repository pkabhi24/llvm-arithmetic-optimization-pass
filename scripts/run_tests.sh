#!/usr/bin/env bash

set -euo pipefail

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

cd "$PROJECT_ROOT"

PLUGIN="build/ArithmeticSimplification.so"

INPUT="tests/arithmetic_cases.ll"
OUTPUT="build/arithmetic_cases_optimized.ll"

echo "=================================="
echo " LLVM Optimization Regression Test"
echo "=================================="

echo "[1/5] Checking plugin..."

test -f "$PLUGIN"

echo "[2/5] Running optimization pass..."

opt-14 \
    -load-pass-plugin "$PLUGIN" \
    -passes=arithmetic-simplify \
    -S "$INPUT" \
    -o "$OUTPUT"

echo "[3/5] Verifying optimized IR..."

opt-14 \
    -passes=verify \
    -disable-output "$OUTPUT"

echo "[4/5] Compiling original and optimized programs..."

clang-14 \
    "$INPUT" \
    tests/test_driver.c \
    -o build/test_original

clang-14 \
    "$OUTPUT" \
    tests/test_driver.c \
    -o build/test_optimized

echo "[5/5] Executing functional tests..."

./build/test_original
./build/test_optimized

echo "=================================="
echo " ALL REGRESSION TESTS PASSED"
echo "=================================="
