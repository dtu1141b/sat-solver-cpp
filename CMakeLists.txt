cmake_minimum_required(VERSION 3.15)

project(SatSolverCpp VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(sat_solver
    src/CNFFormula.cpp
    src/DPLLSolver.cpp
    src/DimacsParser.cpp
    src/NQueensEncoder.cpp
    src/SudokuEncoder.cpp
    src/GraphColoringEncoder.cpp
    src/main.cpp
)

target_include_directories(sat_solver PRIVATE include)

if (MSVC)
    target_compile_options(sat_solver PRIVATE /W4)
else()
    target_compile_options(sat_solver PRIVATE -Wall -Wextra -pedantic)
endif()
