#pragma once

#include "CNFFormula.hpp"

#include <iosfwd>
#include <string>

namespace sat {

class DimacsParser {
public:
    static CNFFormula parse_file(const std::string& path);
    static CNFFormula parse_stream(std::istream& input);
};

} // namespace sat
