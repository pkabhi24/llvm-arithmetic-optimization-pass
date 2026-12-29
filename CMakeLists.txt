cmake_minimum_required(VERSION 3.13)

project(LLVMArithmeticOptimization LANGUAGES C CXX)

find_package(LLVM 14 REQUIRED CONFIG)

message(STATUS "Found LLVM ${LLVM_PACKAGE_VERSION}")

include_directories(${LLVM_INCLUDE_DIRS})

add_definitions(${LLVM_DEFINITIONS})

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(
    ArithmeticSimplification
    MODULE
    src/ArithmeticSimplification.cpp
)

set_target_properties(
    ArithmeticSimplification
    PROPERTIES
    PREFIX ""
)

if(NOT LLVM_ENABLE_RTTI)
    target_compile_options(
        ArithmeticSimplification
        PRIVATE
        -fno-rtti
    )
endif()
