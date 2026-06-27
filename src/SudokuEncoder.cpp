#include "SudokuEncoder.hpp"

#include <cctype>
#include <fstream>
#include <stdexcept>
#include <string>

namespace sat {

SudokuEncoder::Grid SudokuEncoder::load_puzzle(const std::string& path) {
    std::ifstream input(path);
    if (!input) {
        throw std::runtime_error("Could not open Sudoku puzzle: " + path);
    }

    Grid grid{};
    int row = 0;
    std::string line;
    while (std::getline(input, line) && row < 9) {
        int col = 0;
        for (char ch : line) {
            if (col >= 9) {
                break;
            }
            if (ch == '.' || ch == '0') {
                grid[row][col++] = 0;
            } else if (std::isdigit(static_cast<unsigned char>(ch))) {
                grid[row][col++] = ch - '0';
            }
        }
        if (col == 9) {
            ++row;
        }
    }

    if (row != 9) {
        throw std::runtime_error("Sudoku file must contain 9 rows with 9 cells each.");
    }
    return grid;
}

int SudokuEncoder::variable(int row, int col, int digit) {
    return 1 + (row * 9 + col) * 9 + digit;
}

CNFFormula SudokuEncoder::encode(const Grid& grid) {
    CNFFormula formula(9 * 9 * 9);

    // Each cell has exactly one digit.
    for (int row = 0; row < 9; ++row) {
        for (int col = 0; col < 9; ++col) {
            Clause at_least_one;
            for (int digit = 0; digit < 9; ++digit) {
                at_least_one.push_back(variable(row, col, digit));
            }
            formula.add_clause(std::move(at_least_one));

            for (int d1 = 0; d1 < 9; ++d1) {
                for (int d2 = d1 + 1; d2 < 9; ++d2) {
                    formula.add_clause({-variable(row, col, d1), -variable(row, col, d2)});
                }
            }
        }
    }

    // Each row contains every digit exactly once.
    for (int row = 0; row < 9; ++row) {
        for (int digit = 0; digit < 9; ++digit) {
            Clause at_least_one;
            for (int col = 0; col < 9; ++col) {
                at_least_one.push_back(variable(row, col, digit));
            }
            formula.add_clause(std::move(at_least_one));
            for (int c1 = 0; c1 < 9; ++c1) {
                for (int c2 = c1 + 1; c2 < 9; ++c2) {
                    formula.add_clause({-variable(row, c1, digit), -variable(row, c2, digit)});
                }
            }
        }
    }

    // Each column contains every digit exactly once.
    for (int col = 0; col < 9; ++col) {
        for (int digit = 0; digit < 9; ++digit) {
            Clause at_least_one;
            for (int row = 0; row < 9; ++row) {
                at_least_one.push_back(variable(row, col, digit));
            }
            formula.add_clause(std::move(at_least_one));
            for (int r1 = 0; r1 < 9; ++r1) {
                for (int r2 = r1 + 1; r2 < 9; ++r2) {
                    formula.add_clause({-variable(r1, col, digit), -variable(r2, col, digit)});
                }
            }
        }
    }

    // Each 3x3 box contains every digit exactly once.
    for (int box_row = 0; box_row < 3; ++box_row) {
        for (int box_col = 0; box_col < 3; ++box_col) {
            for (int digit = 0; digit < 9; ++digit) {
                Clause at_least_one;
                for (int dr = 0; dr < 3; ++dr) {
                    for (int dc = 0; dc < 3; ++dc) {
                        at_least_one.push_back(variable(3 * box_row + dr, 3 * box_col + dc, digit));
                    }
                }
                formula.add_clause(std::move(at_least_one));

                for (int i = 0; i < 9; ++i) {
                    for (int j = i + 1; j < 9; ++j) {
                        const int r1 = 3 * box_row + i / 3;
                        const int c1 = 3 * box_col + i % 3;
                        const int r2 = 3 * box_row + j / 3;
                        const int c2 = 3 * box_col + j % 3;
                        formula.add_clause({-variable(r1, c1, digit), -variable(r2, c2, digit)});
                    }
                }
            }
        }
    }

    // Given clues.
    for (int row = 0; row < 9; ++row) {
        for (int col = 0; col < 9; ++col) {
            if (grid[row][col] >= 1 && grid[row][col] <= 9) {
                formula.add_clause({variable(row, col, grid[row][col] - 1)});
            }
        }
    }

    return formula;
}

std::vector<std::string> SudokuEncoder::decode_grid(const std::vector<int>& assignment) {
    std::vector<std::string> lines(9, std::string(9, '.'));
    for (int row = 0; row < 9; ++row) {
        for (int col = 0; col < 9; ++col) {
            for (int digit = 0; digit < 9; ++digit) {
                const int var = variable(row, col, digit);
                if (var < static_cast<int>(assignment.size()) && assignment[var] == 1) {
                    lines[row][col] = static_cast<char>('1' + digit);
                }
            }
        }
    }
    return lines;
}

} // namespace sat
