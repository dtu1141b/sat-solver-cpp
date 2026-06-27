#pragma once

#include "CNFFormula.hpp"

#include <array>
#include <string>
#include <vector>

namespace sat {

class SudokuEncoder {
public:
    using Grid = std::array<std::array<int, 9>, 9>; // 0 means empty, 1..9 are clues

    static Grid load_puzzle(const std::string& path);
    static CNFFormula encode(const Grid& grid);
    static int variable(int row, int col, int digit); // row/col/digit are 0-indexed
    static std::vector<std::string> decode_grid(const std::vector<int>& assignment);
};

} // namespace sat
