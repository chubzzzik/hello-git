#pragma once

#include <cstddef>
#include <vector>

#include "../DSU/DSU.h"
#include "../Edge/Edge.h"
#include "../GraphStorages/AdjacencyMatrix.h"
#include "../MergeSort/MergeSort.h"

// если исходный граф несвязный, edges содержит остовный лес (меньше n-1 рёбер) 
struct MstResult {
    std::vector<Edge> edges;
    int totalWeight = 0;
};

inline MstResult kruskal(const AdjacencyMatrix& matrix) {
    const std::size_t n = matrix.size();
    MstResult result;
    if (n == 0) {
        return result;
    }

    std::vector<Edge> edges = toEdgeList(matrix);
    mergeSort(edges); // по весу weight (перегружали оператор <)

    DSU dsu(n);
    result.edges.reserve(n - 1);

    for (const Edge& e : edges) {
        if (result.edges.size() == n - 1) {
            break; // остовное дерево уже построено
        }
        if (dsu.unite(e.u, e.v)) { // true = концы были в разных множествах
            result.edges.push_back(e);
            result.totalWeight += e.weight;
        }
    }
    return result;
}
