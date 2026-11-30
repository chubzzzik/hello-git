#pragma once

#include <cstddef>
#include <queue>
#include <vector>

// Обход в ширину по спискам смежности.
// Возвращает порядок посещения вершин, начиная со start.
// Вершина помечается посещённой при постановке в очередь,
// чтобы не попасть в неё повторно.

inline std::vector<std::size_t> bfs(const std::vector<std::vector<std::size_t>>& adj,
                                    std::size_t start){
    std::vector<bool> visited(adj.size(), false);
    std::vector<std::size_t> order;
    order.reserve(adj.size());

    if (start >= adj.size()){
        return order;
    }

    std::queue<std::size_t> q;
    visited[start] = true;
    q.push(start);

    while (!q.empty()){
        std::size_t v = q.front();
        q.pop();
        order.push_back(v);

        for (std::size_t to : adj[v]){
            if (!visited[to]) {
                visited[to] = true;
                q.push(to);
            }
        }
    }
    return order;
}
