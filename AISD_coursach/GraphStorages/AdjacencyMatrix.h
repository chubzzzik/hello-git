#pragma once

#include <cstddef>
#include <vector>

#include "../Edge/Edge.h"

// Матрица смежности: adjMatrix[u][v] — вес ребра (0 = ребра нет).
using AdjacencyMatrix = std::vector<std::vector<int>>;

// Список рёбер по матрице смежности.
// Берём только верхний треугольник (u < v), чтобы не дублировать рёбра.
inline std::vector<Edge> toEdgeList(const AdjacencyMatrix& matrix) {
    std::vector<Edge> edges;
    const std::size_t n = matrix.size();

    for (std::size_t u = 0; u < n; ++u) {
        for (std::size_t v = u + 1; v < n; ++v) {
            if (matrix[u][v] != 0) {
                edges.push_back(Edge{u, v, matrix[u][v]});
            }
        }
    }
    return edges;
}
