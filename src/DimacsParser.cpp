#include "DimacsParser.hpp"

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace sat {

CNFFormula DimacsParser::parse_file(const std::string& path) {
    std::ifstream input(path);
    if (!input) {
        throw std::runtime_error("Could not open DIMACS file: " + path);
    }
    return parse_stream(input);
}

CNFFormula DimacsParser::parse_stream(std::istream& input) {
    CNFFormula formula;
    int declared_variables = 0;
    int declared_clauses = 0;
    bool saw_problem_line = false;

    Clause current_clause;
    std::string line;
    while (std::getline(input, line)) {
        if (line.empty()) {
            continue;
        }
        if (line[0] == 'c') {
            continue;
        }
        if (line[0] == 'p') {
            std::istringstream header(line);
            std::string p, cnf;
            header >> p >> cnf >> declared_variables >> declared_clauses;
            if (p != "p" || cnf != "cnf" || declared_variables < 0 || declared_clauses < 0) {
                throw std::runtime_error("Invalid DIMACS problem line: " + line);
            }
            formula.set_variable_count(declared_variables);
            saw_problem_line = true;
            continue;
        }

        std::istringstream literals(line);
        int literal = 0;
        while (literals >> literal) {
            if (literal == 0) {
                formula.add_clause(current_clause);
                current_clause.clear();
            } else {
                current_clause.push_back(literal);
            }
        }
    }

    if (!current_clause.empty()) {
        formula.add_clause(current_clause);
    }

    if (!saw_problem_line) {
        formula.set_variable_count(formula.max_variable_in_clauses());
    }

    if (saw_problem_line && formula.clause_count() != declared_clauses) {
        // DIMACS files in the wild sometimes have stale headers. This parser accepts them,
        // but the mismatch is intentionally not fatal for easier experimentation.
    }

    formula.set_variable_count(std::max(formula.variable_count(), formula.max_variable_in_clauses()));
    return formula;
}

} // namespace sat
