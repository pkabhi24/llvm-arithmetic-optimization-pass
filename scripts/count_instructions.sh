#!/usr/bin/env bash

set -euo pipefail

ORIGINAL="tests/arithmetic_cases.ll"
OPTIMIZED="build/arithmetic_cases_optimized.ll"

count_instructions() {
    grep -Ec '^[[:space:]]*%.* = (add|mul) i32' "$1" || true
}

original_count=$(count_instructions "$ORIGINAL")
optimized_count=$(count_instructions "$OPTIMIZED")

echo "LLVM IR Arithmetic Instruction Analysis"
echo "---------------------------------------"
echo "Original arithmetic instructions: $original_count"
echo "Optimized arithmetic instructions: $optimized_count"

if (( original_count > 0 )); then
    reduction=$((100 * (original_count - optimized_count) / original_count))
    echo "Arithmetic instruction reduction: ${reduction}%"
fi
