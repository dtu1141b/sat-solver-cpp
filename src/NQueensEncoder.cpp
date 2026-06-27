#include "NQueensEncoder.hpp"

#include <cmath>
#include <stdexcept>

namespace sat {

int NQueensEncoder::variable(int row, int col, int n) {
    return row * n + col + 1;
}

CNFFormula NQueensEncoder::encode(int n) {
    if (n <= 0) {
        throw std::runtime_error("N-Queens size must be positive.");
    }

    CNFFormula formula(n * n);

    // Each row has exactly one queen.
    for (int row = 0; row < n; ++row) {
        Clause at_least_one;
        for (int col = 0; col < n; ++col) {
            at_least_one.push_back(variable(row, col, n));
        }
        formula.add_clause(std::move(at_least_one));

        for (int c1 = 0; c1 < n; ++c1) {
            for (int c2 = c1 + 1; c2 < n; ++c2) {
                formula.add_clause({-variable(row, c1, n), -variable(row, c2, n)});
            }
        }
    }

    // Each column has at most one queen.
    for (int col = 0; col < n; ++col) {
        for (int r1 = 0; r1 < n; ++r1) {
            for (int r2 = r1 + 1; r2 < n; ++r2) {
                formula.add_clause({-variable(r1, col, n), -variable(r2, col, n)});
            }
        }
    }

    // Diagonals have at most one queen.
    for (int r1 = 0; r1 < n; ++r1) {
        for (int c1 = 0; c1 < n; ++c1) {
            for (int r2 = r1 + 1; r2 < n; ++r2) {
                for (int c2 = 0; c2 < n; ++c2) {
                    if (std::abs(r1 - r2) == std::abs(c1 - c2)) {
                        formula.add_clause({-variable(r1, c1, n), -variable(r2, c2, n)});
                    }
                }
            }
        }
    }

    return formula;
}

std::vector<std::string> NQueensEncoder::decode_board(const std::vector<int>& assignment, int n) {
    std::vector<std::string> board(n, std::string(n, '.'));
    for (int row = 0; row < n; ++row) {
        for (int col = 0; col < n; ++col) {
            const int var = variable(row, col, n);
            if (var < static_cast<int>(assignment.size()) && assignment[var] == 1) {
                board[row][col] = 'Q';
            }
        }
    }
    return board;
}

} // namespace sat
