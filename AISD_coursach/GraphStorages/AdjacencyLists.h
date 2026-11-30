#pragma once

#include <cstddef>
#include <vector>

#include "AdjacencyMatrix.h"

// Списки смежности: adjLists[u] — номера вершин, смежных с u.
using AdjacencyLists = std::vector<std::vector<std::size_t>>;

// Списки смежности по матрице смежности.
// Граф неориентированный: каждое ребро добавляется в оба списка.
inline AdjacencyLists toAdjacencyLists(const AdjacencyMatrix& matrix) {
    const std::size_t n = matrix.size();
    AdjacencyLists lists(n);

    for (std::size_t u = 0; u < n; ++u) {
        for (std::size_t v = u + 1; v < n; ++v) {
            if (matrix[u][v] != 0) {
                lists[u].push_back(v);
                lists[v].push_back(u);
            }
        }
    }
    return lists;
}
