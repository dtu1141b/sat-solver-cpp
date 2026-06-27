#pragma once

#include "CNFFormula.hpp"

#include <string>
#include <vector>

namespace sat {

class NQueensEncoder {
public:
    static CNFFormula encode(int n);
    static int variable(int row, int col, int n); // row/col are 0-indexed
    static std::vector<std::string> decode_board(const std::vector<int>& assignment, int n);
};

} // namespace sat
