#include "CNFFormula.hpp"

#include <algorithm>
#include <cstdlib>

namespace sat {

CNFFormula::CNFFormula(int variable_count) : variable_count_(variable_count) {}

int CNFFormula::variable_count() const {
    return variable_count_;
}

int CNFFormula::clause_count() const {
    return static_cast<int>(clauses_.size());
}

void CNFFormula::set_variable_count(int variable_count) {
    variable_count_ = variable_count;
}

void CNFFormula::add_clause(const Clause& clause) {
    clauses_.push_back(clause);
}

void CNFFormula::add_clause(Clause&& clause) {
    clauses_.push_back(std::move(clause));
}

const std::vector<Clause>& CNFFormula::clauses() const {
    return clauses_;
}

int CNFFormula::max_variable_in_clauses() const {
    int best = 0;
    for (const auto& clause : clauses_) {
        for (int literal : clause) {
            best = std::max(best, std::abs(literal));
        }
    }
    return best;
}

bool CNFFormula::empty() const {
    return clauses_.empty();
}

} // namespace sat
