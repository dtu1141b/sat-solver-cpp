#pragma once

#include <string>
#include <vector>

namespace sat {

using Literal = int;              // positive: x_i, negative: not x_i
using Clause = std::vector<int>;  // disjunction of literals

class CNFFormula {
public:
    CNFFormula() = default;
    explicit CNFFormula(int variable_count);

    int variable_count() const;
    int clause_count() const;

    void set_variable_count(int variable_count);
    void add_clause(const Clause& clause);
    void add_clause(Clause&& clause);

    const std::vector<Clause>& clauses() const;

    int max_variable_in_clauses() const;
    bool empty() const;

private:
    int variable_count_{0};
    std::vector<Clause> clauses_;
};

} // namespace sat
