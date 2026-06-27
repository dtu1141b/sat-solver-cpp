# Test plan

This folder is reserved for future unit tests. For now, use the following smoke tests after building:

```bash
./sat_solver examples/sample.cnf
./sat_solver examples/unsat.cnf
./sat_solver --nqueens 8
./sat_solver --sudoku examples/sudoku_easy.txt
./sat_solver --color examples/graph1.txt 3
```

Expected behavior:

- `sample.cnf` should print `SAT`.
- `unsat.cnf` should print `UNSAT`.
- `--nqueens 8` should print a valid 8x8 queen board.
- `--sudoku examples/sudoku_easy.txt` should print a solved Sudoku grid.
- `--color examples/graph1.txt 3` should print a valid 3-coloring.
