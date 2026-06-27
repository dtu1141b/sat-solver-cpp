#pragma once

#include "CNFFormula.hpp"

#include <cstdint>
#include <vector>

namespace sat {

struct SolverStats {
    std::uint64_t decisions = 0;
    std::uint64_t recursive_calls = 0;
    std::uint64_t unit_propagations = 0;
    std::uint64_t pure_literal_assignments = 0;
};

struct SolveResult {
    bool satisfiable = false;
    std::vector<int> assignment; // index 1..n, values: -1 unassigned, 0 false, 1 true
    SolverStats stats;
};

class DPLLSolver {
public:
    explicit DPLLSolver(bool enable_pure_literal_elimination = true);

    SolveResult solve(const CNFFormula& formula);

private:
    bool enable_pure_literal_elimination_;
    SolverStats stats_;

    bool dpll(const CNFFormula& formula, std::vector<int>& assignment);
    bool simplify_until_fixed_point(const CNFFormula& formula, std::vector<int>& assignment);
    bool unit_propagate_once(const CNFFormula& formula, std::vector<int>& assignment, bool& changed);
    bool pure_literal_eliminate_once(const CNFFormula& formula, std::vector<int>& assignment, bool& changed);

    bool all_clauses_satisfied(const CNFFormula& formula, const std::vector<int>& assignment) const;
    bool clause_satisfied(const Clause& clause, const std::vector<int>& assignment) const;
    bool literal_satisfied(int literal, const std::vector<int>& assignment) const;
    bool literal_false(int literal, const std::vector<int>& assignment) const;

    bool assign_literal(int literal, std::vector<int>& assignment);
    int choose_branch_variable(const CNFFormula& formula, const std::vector<int>& assignment) const;
};

} // namespace sat
