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
    src/TableInfo.cpp
    src/CallSiteFinder.cpp
    src/CallGraph.cpp
    src/SigAnalysis.cpp
    src/Devirtualize.cpp
    src/Report.cpp
    src/ICFG.cpp
    src/TypeDomain.cpp
    src/FlowFunctions.cpp
    src/RHSSolver.cpp
    src/RHSPruner.cpp
    src/TaintDomain.cpp
    src/TaintFlowFunctions.cpp
    src/TaintSolver.cpp
    src/TaintChecker.cpp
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

# Unit test: TableInfo parsing and mutability
add_executable(test-tableinfo
    tests/test_tableinfo.cpp
)
target_link_libraries(test-tableinfo PRIVATE WasmAnalysisLib)

# Unit test: CallSiteFinder classification
add_executable(test-callsitefinder
    tests/test_callsitefinder.cpp
)
target_link_libraries(test-callsitefinder PRIVATE WasmAnalysisLib)

# Unit test: CallGraph data structure
add_executable(test-callgraph
    tests/test_callgraph.cpp
)
target_link_libraries(test-callgraph PRIVATE WasmAnalysisLib)

# Unit test: SigAnalysis resolution
add_executable(test-siganalysis
    tests/test_siganalysis.cpp
)
target_link_libraries(test-siganalysis PRIVATE WasmAnalysisLib)

# Unit test: Devirtualizer transform pass
add_executable(test-devirtualize
    tests/test_devirtualize.cpp
)
target_link_libraries(test-devirtualize PRIVATE WasmAnalysisLib)

# Unit test: Report generator and 3 baselines
add_executable(test-report
    tests/test_report.cpp
)
target_link_libraries(test-report PRIVATE WasmAnalysisLib)

# Unit test: ICFG graph construction
add_executable(test-icfg
    tests/test_icfg.cpp
)
target_link_libraries(test-icfg PRIVATE WasmAnalysisLib)

# Unit test: Type & Index Domain definition
add_executable(test-typedomain
    tests/test_typedomain.cpp
)
target_link_libraries(test-typedomain PRIVATE WasmAnalysisLib)

# Unit test: FlowFunctions & Transfer Logic
add_executable(test-flowfunctions
    tests/test_flowfunctions.cpp
)
target_link_libraries(test-flowfunctions PRIVATE WasmAnalysisLib)

# Unit test: RHS / IFDS Worklist Solver
add_executable(test-rhs-solver
    tests/test_rhs_solver.cpp
)
target_link_libraries(test-rhs-solver PRIVATE WasmAnalysisLib)

# Unit test: RHS Pruner Pass
add_executable(test-rhs-pruner
    tests/test_rhs_pruner.cpp
)
target_link_libraries(test-rhs-pruner PRIVATE WasmAnalysisLib)

# Soundness check on microbenchmarks
add_executable(test-soundness
    tests/test_soundness.cpp
)
target_link_libraries(test-soundness PRIVATE WasmAnalysisLib)

# Unit test: Taint domain and specification
add_executable(test-taintdomain
    tests/test_taintdomain.cpp
)
target_link_libraries(test-taintdomain PRIVATE WasmAnalysisLib)

# Unit test: Taint flow functions and stack model
add_executable(test-taintflow
    tests/test_taintflow.cpp
)
target_link_libraries(test-taintflow PRIVATE WasmAnalysisLib)

# Unit test: IFDS Taint Worklist Solver
add_executable(test-taintsolver
    tests/test_taintsolver.cpp
)
target_link_libraries(test-taintsolver PRIVATE WasmAnalysisLib)

# Unit test: Vulnerability Checker and Diagnostics
add_executable(test-taintchecker
    tests/test_taintchecker.cpp
)
target_link_libraries(test-taintchecker PRIVATE WasmAnalysisLib)

# Enable CTest
enable_testing()
add_test(NAME test-wasmsig COMMAND test-wasmsig)
add_test(NAME test-tableinfo COMMAND test-tableinfo)
add_test(NAME test-callsitefinder COMMAND test-callsitefinder)
add_test(NAME test-callgraph COMMAND test-callgraph)
add_test(NAME test-siganalysis COMMAND test-siganalysis)
add_test(NAME test-devirtualize COMMAND test-devirtualize)
add_test(NAME test-report COMMAND test-report)
add_test(NAME test-icfg COMMAND test-icfg "${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures")
add_test(NAME test-typedomain COMMAND test-typedomain)
add_test(NAME test-flowfunctions COMMAND test-flowfunctions "${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures")
add_test(NAME test-rhs-solver COMMAND test-rhs-solver "${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures")
add_test(NAME test-rhs-pruner COMMAND test-rhs-pruner "${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures")
add_test(NAME test-soundness COMMAND test-soundness "${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures")
add_test(NAME test-taintdomain COMMAND test-taintdomain)
add_test(NAME test-taintflow COMMAND test-taintflow)
add_test(NAME test-taintsolver COMMAND test-taintsolver)
add_test(NAME test-taintchecker COMMAND test-taintchecker)

# Benchmark evaluation: That's a Tough Call (ISSTA 2023)
find_package(Python3 COMPONENTS Interpreter QUIET)
if(Python3_FOUND)
    add_test(NAME test-toughcall COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tests/eval_toughcall.py
        --bin=${CMAKE_CURRENT_BINARY_DIR}/icall-resolve
        --fixtures=${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures/toughcall
    )
    add_test(NAME test-juliet COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tests/juliet_eval/eval_juliet.py
        --bin=${CMAKE_CURRENT_BINARY_DIR}/icall-resolve
        --fixtures=${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures/juliet
    )
endif()








