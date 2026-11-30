#pragma once

#include <cstddef>
#include <vector>

#include "../Edge/Edge.h"

// Матрица инцидентности: строки — вершины, столбцы — рёбра.
// incidence[u][e] = 1, если вершина u инцидентна ребру e, иначе 0.
using IncidenceMatrix = std::vector<std::vector<int>>;

// Матрица инцидентности по списку рёбер.
// n — число вершин (может быть больше, чем встречается в рёбрах).
inline IncidenceMatrix toIncidenceMatrix(const std::vector<Edge>& edges, std::size_t n) {
    IncidenceMatrix incidence(n, std::vector<int>(edges.size(), 0));

    for (std::size_t e = 0; e < edges.size(); ++e) {
        incidence[edges[e].u][e] = 1;
        incidence[edges[e].v][e] = 1;
    }
    return incidence;
}
