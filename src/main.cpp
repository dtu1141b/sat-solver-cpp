#include "DPLLSolver.hpp"
#include "DimacsParser.hpp"
#include "GraphColoringEncoder.hpp"
#include "NQueensEncoder.hpp"
#include "SudokuEncoder.hpp"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

using sat::CNFFormula;
using sat::DPLLSolver;
using sat::DimacsParser;
using sat::GraphColoringEncoder;
using sat::NQueensEncoder;
using sat::SolveResult;
using sat::SudokuEncoder;

namespace {

void print_usage() {
    std::cout << "Usage:\n"
              << "  sat_solver <file.cnf> [--no-pure]\n"
              << "  sat_solver --nqueens <N> [--no-pure]\n"
              << "  sat_solver --sudoku <puzzle.txt> [--no-pure]\n"
              << "  sat_solver --color <graph.txt> <colors> [--no-pure]\n\n"
              << "Examples:\n"
              << "  sat_solver examples/sample.cnf\n"
              << "  sat_solver --nqueens 8\n"
              << "  sat_solver --sudoku examples/sudoku_easy.txt\n"
              << "  sat_solver --color examples/graph1.txt 3\n";
}

bool contains_flag(int argc, char** argv, const std::string& flag) {
    for (int i = 1; i < argc; ++i) {
        if (argv[i] == flag) {
            return true;
        }
    }
    return false;
}

void print_stats(const CNFFormula& formula, const SolveResult& result, double seconds) {
    std::cout << (result.satisfiable ? "SAT" : "UNSAT") << "\n";
    std::cout << "Variables: " << formula.variable_count() << "\n";
    std::cout << "Clauses: " << formula.clause_count() << "\n";
    std::cout << "Decisions: " << result.stats.decisions << "\n";
    std::cout << "Recursive calls: " << result.stats.recursive_calls << "\n";
    std::cout << "Unit propagations: " << result.stats.unit_propagations << "\n";
    std::cout << "Pure literal assignments: " << result.stats.pure_literal_assignments << "\n";
    std::cout << "Time: " << std::fixed << std::setprecision(6) << seconds << "s\n";
}

SolveResult solve_formula(const CNFFormula& formula, bool use_pure_literals, double& seconds) {
    DPLLSolver solver(use_pure_literals);
    const auto start = std::chrono::steady_clock::now();
    SolveResult result = solver.solve(formula);
    const auto end = std::chrono::steady_clock::now();
    seconds = std::chrono::duration<double>(end - start).count();
    return result;
}

} // namespace

int main(int argc, char** argv) {
    try {
        if (argc < 2) {
            print_usage();
            return 1;
        }

        const bool use_pure_literals = !contains_flag(argc, argv, "--no-pure");
        const std::string mode = argv[1];

        if (mode == "--help" || mode == "-h") {
            print_usage();
            return 0;
        }

        if (mode == "--nqueens") {
            if (argc < 3) {
                throw std::runtime_error("Missing N for --nqueens.");
            }
            const int n = std::stoi(argv[2]);
            CNFFormula formula = NQueensEncoder::encode(n);
            double seconds = 0.0;
            SolveResult result = solve_formula(formula, use_pure_literals, seconds);
            print_stats(formula, result, seconds);

            if (result.satisfiable) {
                std::cout << "\nBoard:\n";
                for (const auto& row : NQueensEncoder::decode_board(result.assignment, n)) {
                    std::cout << row << "\n";
                }
            }
            return 0;
        }

        if (mode == "--sudoku") {
            if (argc < 3) {
                throw std::runtime_error("Missing puzzle path for --sudoku.");
            }
            const auto grid = SudokuEncoder::load_puzzle(argv[2]);
            CNFFormula formula = SudokuEncoder::encode(grid);
            double seconds = 0.0;
            SolveResult result = solve_formula(formula, use_pure_literals, seconds);
            print_stats(formula, result, seconds);

            if (result.satisfiable) {
                std::cout << "\nSolved grid:\n";
                for (const auto& row : SudokuEncoder::decode_grid(result.assignment)) {
                    std::cout << row << "\n";
                }
            }
            return 0;
        }

        if (mode == "--color") {
            if (argc < 4) {
                throw std::runtime_error("Usage: sat_solver --color <graph.txt> <colors>.");
            }
            const auto graph = GraphColoringEncoder::load_graph(argv[2]);
            const int colors = std::stoi(argv[3]);
            CNFFormula formula = GraphColoringEncoder::encode(graph, colors);
            double seconds = 0.0;
            SolveResult result = solve_formula(formula, use_pure_literals, seconds);
            print_stats(formula, result, seconds);

            if (result.satisfiable) {
                std::cout << "\nColoring:\n";
                const auto coloring = GraphColoringEncoder::decode_coloring(result.assignment, graph.vertices, colors);
                for (int vertex = 1; vertex <= graph.vertices; ++vertex) {
                    std::cout << "v" << vertex << " -> color " << coloring[vertex] << "\n";
                }
            }
            return 0;
        }

        // Default mode: parse a DIMACS CNF file.
        CNFFormula formula = DimacsParser::parse_file(mode);
        double seconds = 0.0;
        SolveResult result = solve_formula(formula, use_pure_literals, seconds);
        print_stats(formula, result, seconds);

        if (result.satisfiable) {
            std::cout << "\nAssignment:\n";
            for (int variable = 1; variable < static_cast<int>(result.assignment.size()); ++variable) {
                const int value = result.assignment[variable];
                std::cout << "x" << variable << " = "
                          << (value == 1 ? "true" : value == 0 ? "false" : "unassigned") << "\n";
            }
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << "\n\n";
        print_usage();
        return 1;
    }
}
