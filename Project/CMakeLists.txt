cmake_minimum_required(VERSION 3.16)
project(WasmStaticAnalysis LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(-Wall -Wextra -Wpedantic)

# Find LLVM 14 (available inside distrobox container at /usr/lib/llvm-14)
find_package(LLVM 14 REQUIRED CONFIG)
message(STATUS "Found LLVM ${LLVM_PACKAGE_VERSION}")
message(STATUS "Using LLVMConfig.cmake in: ${LLVM_DIR}")

include_directories(SYSTEM ${LLVM_INCLUDE_DIRS})
separate_arguments(LLVM_DEFINITIONS_LIST NATIVE_COMMAND ${LLVM_DEFINITIONS})
add_definitions(${LLVM_DEFINITIONS_LIST})

# Analysis static library
add_library(WasmAnalysisLib STATIC
    src/WasmSig.cpp
)
target_link_libraries(WasmAnalysisLib PUBLIC LLVM)
target_include_directories(WasmAnalysisLib PUBLIC include/)

# Main driver executable
add_executable(icall-resolve
    src/main.cpp
)
target_link_libraries(icall-resolve PRIVATE WasmAnalysisLib)

# Unit test: WasmSig normalization
add_executable(test-wasmsig
    tests/test_wasmsig.cpp
)
target_link_libraries(test-wasmsig PRIVATE WasmAnalysisLib)
