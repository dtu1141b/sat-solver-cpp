#pragma once

#include "CNFFormula.hpp"

#include <string>
#include <utility>
#include <vector>

namespace sat {

struct Graph {
    int vertices = 0;
    std::vector<std::pair<int, int>> edges; // vertices are 1-indexed
};

class GraphColoringEncoder {
public:
    static Graph load_graph(const std::string& path);
    static CNFFormula encode(const Graph& graph, int colors);
    static int variable(int vertex, int color, int colors); // vertex/color are 1-indexed
    static std::vector<int> decode_coloring(const std::vector<int>& assignment, int vertices, int colors);
};

} // namespace sat
