#pragma once

#include <cstddef>
#include <vector>

// Рекурсивный обход в глубину по спискам смежности.
// Возвращает порядок посещения вершин, начиная со start.
// Вершины вне компоненты start в результат не попадают.

inline void dfsImpl(const std::vector<std::vector<std::size_t>>& adj,
                    std::size_t v,
                    std::vector<bool>& visited,
                    std::vector<std::size_t>& order){
    visited[v] = true;
    order.push_back(v);

    for (std::size_t to : adj[v]){
        if (!visited[to]) {
            dfsImpl(adj, to, visited, order);
        }
    }
}

inline std::vector<std::size_t> dfs(const std::vector<std::vector<std::size_t>>& adj,
                                    std::size_t start){
    std::vector<bool> visited(adj.size(), false);
    std::vector<std::size_t> order;
    order.reserve(adj.size());

    if (start < adj.size()){
        dfsImpl(adj, start, visited, order);
    }
    return order;
}
