# LLVM Arithmetic Optimization Pass

A custom LLVM Intermediate Representation (IR) optimization pass
implemented in C++ using LLVM 14 and the New Pass Manager.

This project demonstrates compiler optimization development,
LLVM IR transformations, instruction analysis, and regression testing.

## Project Overview

The optimization pass identifies and eliminates redundant integer
arithmetic operations in LLVM IR.

The project was developed to explore LLVM compiler internals,
optimization techniques, and compiler correctness validation.

### Supported Optimizations

| Original Operation | Optimized Result |
|-------------------|------------------|
| x + 0 | x |
| 0 + x | x |
| x * 1 | x |
| 1 * x | x |

The pass operates on integer addition and multiplication instructions.

## Example

### Original LLVM IR

```llvm
define i32 @calculate(i32 %x) {
entry:
  %a = add i32 %x, 0
  %b = mul i32 %a, 1
  ret i32 %b
}
```

### Optimized LLVM IR

```llvm
define i32 @calculate(i32 %x) {
entry:
  ret i32 %x
}
```

The optimization removes redundant arithmetic instructions
while preserving the expected behavior of the tested programs.

## Technologies Used

- C++17
- LLVM 14
- LLVM New Pass Manager
- Clang 14
- CMake
- Ninja
- Bash
- Ubuntu 22.04 LTS

## Project Structure

```text
llvm-optimization-project/
├── CMakeLists.txt
├── README.md
├── .gitignore
├── src/
│   └── ArithmeticSimplification.cpp
├── tests/
│   ├── arithmetic.ll
│   ├── arithmetic_cases.ll
│   ├── negative_cases.ll
│   └── test_driver.c
├── scripts/
│   ├── run_tests.sh
│   └── count_instructions.sh
└── examples/
    └── example.c
```

## Prerequisites

Install the required development tools on Ubuntu 22.04:

```bash
sudo apt update

sudo apt install -y \
    clang-14 \
    llvm-14 \
    llvm-14-dev \
    llvm-14-tools \
    cmake \
    ninja-build \
    build-essential \
    git
```

## Build Instructions

Clone the repository:

```bash
git clone https://github.com/pkabhi24/llvm-arithmetic-optimization-pass.git

cd llvm-arithmetic-optimization-pass
```

Configure the project:

```bash
cmake -S . -B build \
    -G Ninja \
    -DLLVM_DIR="$(llvm-config-14 --cmakedir)"
```

Build the LLVM pass:

```bash
cmake --build build
```

The build generates:

```text
build/ArithmeticSimplification.so
```

## Running the Optimization Pass

Execute the custom pass:

```bash
opt-14 \
    -load-pass-plugin ./build/ArithmeticSimplification.so \
    -passes=arithmetic-simplify \
    -S tests/arithmetic_cases.ll \
    -o build/arithmetic_cases_optimized.ll
```

Inspect the optimized IR:

```bash
cat build/arithmetic_cases_optimized.ll
```

## Regression Testing

The project includes automated regression testing.

Run:

```bash
./scripts/run_tests.sh
```

The regression suite performs:

1. LLVM pass execution.
2. LLVM IR verification.
3. Compilation of original and optimized IR.
4. Functional testing.
5. Comparison against expected results.

### Verified Test Results

- Four arithmetic identity transformations passed.
- Original program functional tests passed.
- Optimized program functional tests passed.
- LLVM IR verification passed.
- Negative tests confirmed non-identity arithmetic operations
  were preserved.

## Optimization Analysis

### LLVM IR Instruction Reduction

| Metric | Original | Optimized |
|--------|----------|-----------|
| Arithmetic IR instructions | 4 | 0 |

Arithmetic instruction reduction: **100%**

This result applies only to the four targeted arithmetic
instructions in the test suite.

### x86-64 Assembly Comparison

Assembly was generated using Clang 14 at optimization level O0.

| Metric | Original | Optimized |
|--------|----------|-----------|
| Assembly instructions | 12 | 8 |

Observed instruction-count reduction: **33.3%**

This is a static instruction-count comparison for the test
functions, not a measured runtime performance improvement.

### Comparison with LLVM InstCombine

The custom optimization pass was compared against LLVM's
built-in InstCombine pass.

Both produced identical LLVM IR for the four tested
arithmetic identity transformations.

## Implementation Details

The optimization pass:

1. Traverses LLVM functions and basic blocks.
2. Inspects binary arithmetic instructions.
3. Identifies arithmetic identity patterns.
4. Replaces instruction uses with equivalent operands.
5. Removes redundant instructions.
6. Reports preserved analyses to LLVM's pass manager.

The implementation uses LLVM APIs including:

- BinaryOperator
- ConstantInt
- PassInfoMixin
- FunctionAnalysisManager
- PreservedAnalyses
- PassBuilder
- PassPluginLibraryInfo

## Limitations

- Currently supports four arithmetic identity patterns.
- Does not implement floating-point arithmetic optimizations.
- Does not perform target-specific backend optimization.
- Functional tests cover representative inputs, not all possible
  inputs or program behaviors.
- Performance measurements are limited to instruction-count analysis.

## Future Improvements

- Multiplication strength reduction.
- Additional arithmetic simplification patterns.
- Expanded regression testing.
- Automated assembly analysis.
- Performance benchmarking.
- Investigation of target-specific code generation.

## Author

**Prem Kumar P**

Compiler Engineer

GitHub: https://github.com/pkabhi24

## Disclaimer

This is an independent educational compiler engineering project.

It is not affiliated with or endorsed by the LLVM project
or Qualcomm.
