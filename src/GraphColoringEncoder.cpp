#include "GraphColoringEncoder.hpp"

#include <fstream>
#include <stdexcept>

namespace sat {

Graph GraphColoringEncoder::load_graph(const std::string& path) {
    std::ifstream input(path);
    if (!input) {
        throw std::runtime_error("Could not open graph file: " + path);
    }

    Graph graph;
    int edge_count = 0;
    input >> graph.vertices >> edge_count;
    if (graph.vertices <= 0 || edge_count < 0) {
        throw std::runtime_error("Graph file must start with: <vertices> <edges>.");
    }

    for (int i = 0; i < edge_count; ++i) {
        int u = 0;
        int v = 0;
        input >> u >> v;
        if (!input || u < 1 || v < 1 || u > graph.vertices || v > graph.vertices || u == v) {
            throw std::runtime_error("Invalid edge in graph file. Use 1-indexed vertices.");
        }
        graph.edges.push_back({u, v});
    }
    return graph;
}

int GraphColoringEncoder::variable(int vertex, int color, int colors) {
    return (vertex - 1) * colors + color;
}

CNFFormula GraphColoringEncoder::encode(const Graph& graph, int colors) {
    if (graph.vertices <= 0 || colors <= 0) {
        throw std::runtime_error("Graph coloring requires positive vertex and color counts.");
    }

    CNFFormula formula(graph.vertices * colors);

    // Every vertex has exactly one color.
    for (int vertex = 1; vertex <= graph.vertices; ++vertex) {
        Clause at_least_one;
        for (int color = 1; color <= colors; ++color) {
            at_least_one.push_back(variable(vertex, color, colors));
        }
        formula.add_clause(std::move(at_least_one));

        for (int c1 = 1; c1 <= colors; ++c1) {
            for (int c2 = c1 + 1; c2 <= colors; ++c2) {
                formula.add_clause({-variable(vertex, c1, colors), -variable(vertex, c2, colors)});
            }
        }
    }

    // Adjacent vertices cannot share a color.
    for (const auto& [u, v] : graph.edges) {
        for (int color = 1; color <= colors; ++color) {
            formula.add_clause({-variable(u, color, colors), -variable(v, color, colors)});
        }
    }

    return formula;
}

std::vector<int> GraphColoringEncoder::decode_coloring(const std::vector<int>& assignment, int vertices, int colors) {
    std::vector<int> coloring(vertices + 1, 0);
    for (int vertex = 1; vertex <= vertices; ++vertex) {
        for (int color = 1; color <= colors; ++color) {
            const int var = variable(vertex, color, colors);
            if (var < static_cast<int>(assignment.size()) && assignment[var] == 1) {
                coloring[vertex] = color;
                break;
            }
        }
    }
    return coloring;
}

} // namespace sat
