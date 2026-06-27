# DPLL-Based SAT Solver in C++

A small educational Boolean SAT solver written in modern C++. The solver supports standard DIMACS CNF input and includes encoders for classic constraint-satisfaction problems such as N-Queens, Sudoku, and Graph Coloring.

This project is intended to demonstrate data structures, recursion/backtracking, Boolean logic, problem reduction, and clean C++ project organization.

## Features

- DIMACS CNF parser
- Recursive DPLL solver
- Unit propagation
- Pure literal elimination
- Simple occurrence-based branching heuristic
- Assignment reconstruction
- N-Queens SAT encoding
- Sudoku SAT encoding
- Graph Coloring SAT encoding
- Runtime and solver-statistics reporting

## Repository structure

```text
sat-solver-cpp/
├── include/
│   ├── CNFFormula.hpp
│   ├── DPLLSolver.hpp
│   ├── DimacsParser.hpp
│   ├── SudokuEncoder.hpp
│   ├── NQueensEncoder.hpp
│   └── GraphColoringEncoder.hpp
├── src/
│   ├── CNFFormula.cpp
│   ├── DPLLSolver.cpp
│   ├── DimacsParser.cpp
│   ├── SudokuEncoder.cpp
│   ├── NQueensEncoder.cpp
│   ├── GraphColoringEncoder.cpp
│   └── main.cpp
├── examples/
│   ├── sample.cnf
│   ├── unsat.cnf
│   ├── sudoku_easy.txt
│   └── graph1.txt
├── tests/
├── CMakeLists.txt
├── .gitignore
├── LICENSE
└── README.md
```

## Build instructions

### Option 1: Visual Studio

1. Open Visual Studio.
2. Select **Open a local folder**.
3. Open the `sat-solver-cpp` folder.
4. Visual Studio should detect `CMakeLists.txt` automatically.
5. Build the `sat_solver` target.
6. Run the executable from the generated build directory.

### Option 2: Command line with CMake

```bash
cmake -S . -B build
cmake --build build
```

On Windows, the executable will usually be inside a folder such as:

```text
build/Debug/sat_solver.exe
```

On Linux/macOS, it will usually be:

```text
build/sat_solver
```

## Usage

### Solve a DIMACS CNF file

```bash
./sat_solver examples/sample.cnf
```

### Solve an unsatisfiable formula

```bash
./sat_solver examples/unsat.cnf
```

### Solve N-Queens

```bash
./sat_solver --nqueens 8
```

### Solve Sudoku

```bash
./sat_solver --sudoku examples/sudoku_easy.txt
```

Sudoku input format: 9 lines with 9 characters each. Use digits `1` to `9` for clues and `0` or `.` for empty cells.

Example:

```text
530070000
600195000
098000060
800060003
400803001
700020006
060000280
000419005
000080079
```

### Solve Graph Coloring

```bash
./sat_solver --color examples/graph1.txt 3
```

Graph input format:

```text
<number_of_vertices> <number_of_edges>
<u1> <v1>
<u2> <v2>
...
```

Vertices are 1-indexed.

## Solver overview

The solver implements the DPLL algorithm:

1. Apply unit propagation.
2. Apply pure literal elimination.
3. Check if all clauses are satisfied.
4. Check if any clause is contradicted.
5. Choose an unassigned variable using an occurrence-based heuristic.
6. Recursively branch on true and false assignments.

The formula is represented using simple vectors:

```cpp
using Literal = int;
using Clause = std::vector<int>;
```

A positive integer represents a variable, and a negative integer represents its negation. For example, `-3` means `not x3`.

## Example output

```text
SAT
Variables: 64
Clauses: 736
Decisions: 7
Recursive calls: 12
Unit propagations: 113
Pure literal assignments: 0
Time: 0.001511s

Board:
....Q...
......Q.
.Q......
...Q....
.......Q
Q.......
..Q.....
.....Q..
```

## Possible future improvements

- Watched literals for faster unit propagation
- Clause learning
- VSIDS-style branching heuristic
- Restart strategy
- Better benchmark suite
- CSV export for performance comparisons

## Resume wording

**DPLL-Based SAT Solver for Constraint Satisfaction Problems — C++**

- Implemented a Boolean SAT solver in C++ with DIMACS CNF parsing, recursive DPLL search, unit propagation, pure literal elimination, and branching heuristics.
- Designed CNF encodings for Sudoku, N-Queens, and graph coloring, reducing classic constraint-satisfaction problems to Boolean satisfiability.
- Benchmarked solver performance across varying problem sizes, tracking variables, clauses, decisions, unit propagations, and runtime.
