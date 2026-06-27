#include "DPLLSolver.hpp"

#include <algorithm>
#include <cstdlib>
#include <stdexcept>

namespace sat {

DPLLSolver::DPLLSolver(bool enable_pure_literal_elimination)
    : enable_pure_literal_elimination_(enable_pure_literal_elimination) {}

SolveResult DPLLSolver::solve(const CNFFormula& formula) {
    const int n = std::max(formula.variable_count(), formula.max_variable_in_clauses());
    std::vector<int> assignment(n + 1, -1);

    stats_ = SolverStats{};
    const bool ok = dpll(formula, assignment);

    SolveResult result;
    result.satisfiable = ok;
    result.assignment = std::move(assignment);
    result.stats = stats_;
    return result;
}

bool DPLLSolver::dpll(const CNFFormula& formula, std::vector<int>& assignment) {
    ++stats_.recursive_calls;

    if (!simplify_until_fixed_point(formula, assignment)) {
        return false;
    }

    if (all_clauses_satisfied(formula, assignment)) {
        return true;
    }

    const int variable = choose_branch_variable(formula, assignment);
    if (variable == 0) {
        return false;
    }

    ++stats_.decisions;

    {
        auto branch = assignment;
        branch[variable] = 1;
        if (dpll(formula, branch)) {
            assignment = std::move(branch);
            return true;
        }
    }

    {
        auto branch = assignment;
        branch[variable] = 0;
        if (dpll(formula, branch)) {
            assignment = std::move(branch);
            return true;
        }
    }

    return false;
}

bool DPLLSolver::simplify_until_fixed_point(const CNFFormula& formula, std::vector<int>& assignment) {
    bool changed = true;
    while (changed) {
        changed = false;
        if (!unit_propagate_once(formula, assignment, changed)) {
            return false;
        }
        if (enable_pure_literal_elimination_) {
            if (!pure_literal_eliminate_once(formula, assignment, changed)) {
                return false;
            }
        }
    }
    return true;
}

bool DPLLSolver::unit_propagate_once(const CNFFormula& formula, std::vector<int>& assignment, bool& changed) {
    bool local_change = true;
    while (local_change) {
        local_change = false;

        for (const auto& clause : formula.clauses()) {
            bool satisfied = false;
            int unassigned_count = 0;
            int last_unassigned_literal = 0;

            for (int literal : clause) {
                if (literal_satisfied(literal, assignment)) {
                    satisfied = true;
                    break;
                }
                if (!literal_false(literal, assignment)) {
                    ++unassigned_count;
                    last_unassigned_literal = literal;
                }
            }

            if (satisfied) {
                continue;
            }

            if (unassigned_count == 0) {
                return false;
            }

            if (unassigned_count == 1) {
                if (!assign_literal(last_unassigned_literal, assignment)) {
                    return false;
                }
                ++stats_.unit_propagations;
                changed = true;
                local_change = true;
            }
        }
    }
    return true;
}

bool DPLLSolver::pure_literal_eliminate_once(const CNFFormula& formula, std::vector<int>& assignment, bool& changed) {
    const int n = static_cast<int>(assignment.size()) - 1;
    std::vector<int> polarity(n + 1, 0); // 0 unseen, 1 positive, -1 negative, 2 both

    for (const auto& clause : formula.clauses()) {
        if (clause_satisfied(clause, assignment)) {
            continue;
        }
        for (int literal : clause) {
            const int variable = std::abs(literal);
            if (variable <= 0 || variable > n || assignment[variable] != -1) {
                continue;
            }
            const int sign = literal > 0 ? 1 : -1;
            if (polarity[variable] == 0) {
                polarity[variable] = sign;
            } else if (polarity[variable] != sign) {
                polarity[variable] = 2;
            }
        }
    }

    for (int variable = 1; variable <= n; ++variable) {
        if (assignment[variable] == -1 && (polarity[variable] == 1 || polarity[variable] == -1)) {
            assignment[variable] = polarity[variable] == 1 ? 1 : 0;
            ++stats_.pure_literal_assignments;
            changed = true;
        }
    }

    return true;
}

bool DPLLSolver::all_clauses_satisfied(const CNFFormula& formula, const std::vector<int>& assignment) const {
    for (const auto& clause : formula.clauses()) {
        if (!clause_satisfied(clause, assignment)) {
            return false;
        }
    }
    return true;
}

bool DPLLSolver::clause_satisfied(const Clause& clause, const std::vector<int>& assignment) const {
    for (int literal : clause) {
        if (literal_satisfied(literal, assignment)) {
            return true;
        }
    }
    return false;
}

bool DPLLSolver::literal_satisfied(int literal, const std::vector<int>& assignment) const {
    const int variable = std::abs(literal);
    if (variable <= 0 || variable >= static_cast<int>(assignment.size())) {
        throw std::runtime_error("Literal uses a variable outside the assignment range.");
    }
    if (assignment[variable] == -1) {
        return false;
    }
    return (literal > 0 && assignment[variable] == 1) || (literal < 0 && assignment[variable] == 0);
}

bool DPLLSolver::literal_false(int literal, const std::vector<int>& assignment) const {
    const int variable = std::abs(literal);
    if (variable <= 0 || variable >= static_cast<int>(assignment.size())) {
        throw std::runtime_error("Literal uses a variable outside the assignment range.");
    }
    if (assignment[variable] == -1) {
        return false;
    }
    return !literal_satisfied(literal, assignment);
}

bool DPLLSolver::assign_literal(int literal, std::vector<int>& assignment) {
    const int variable = std::abs(literal);
    const int value = literal > 0 ? 1 : 0;
    if (variable <= 0 || variable >= static_cast<int>(assignment.size())) {
        throw std::runtime_error("Literal uses a variable outside the assignment range.");
    }
    if (assignment[variable] != -1 && assignment[variable] != value) {
        return false;
    }
    assignment[variable] = value;
    return true;
}

int DPLLSolver::choose_branch_variable(const CNFFormula& formula, const std::vector<int>& assignment) const {
    const int n = static_cast<int>(assignment.size()) - 1;
    std::vector<int> occurrence_score(n + 1, 0);

    for (const auto& clause : formula.clauses()) {
        if (clause_satisfied(clause, assignment)) {
            continue;
        }
        for (int literal : clause) {
            const int variable = std::abs(literal);
            if (variable > 0 && variable <= n && assignment[variable] == -1) {
                ++occurrence_score[variable];
            }
        }
    }

    int best_variable = 0;
    int best_score = -1;
    for (int variable = 1; variable <= n; ++variable) {
        if (assignment[variable] == -1 && occurrence_score[variable] > best_score) {
            best_score = occurrence_score[variable];
            best_variable = variable;
        }
    }
    return best_variable;
}

} // namespace sat
