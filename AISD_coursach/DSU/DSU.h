#pragma once

#include <cstddef>
#include <numeric>
#include <vector>

//Disjoint Set Union - СНМ по-русски короче
// find — с сжатием пути, unite — по размеру дерева
class DSU {
public:
    explicit DSU(std::size_t n) : parent_(n), size_(n, 1) {
        // каждая вершина изначально корень своего множества
        std::iota(parent_.begin(), parent_.end(), 0); // 0 1 2 ... n-1 в parent_
    }

    // Корень множества, содержащего v.
    // Сжатие пути: все вершины на пути к корню начинают указывать прямо на него.
    std::size_t find(std::size_t v) {
        while (parent_[v] != v) {
            parent_[v] = parent_[parent_[v]]; // подъём сразу через два уровня
            v = parent_[v];
        }
        return v;
    }

    bool unite(std::size_t a, std::size_t b) {
        a = find(a);
        b = find(b);
        if (a == b) {
            return false;
        }
        // меньшее дерево подвешиваем к большему
        if (size_[a] < size_[b]) {
            std::swap(a, b);
        }
        parent_[b] = a;
        size_[a] += size_[b];
        return true;
    }

private:
    std::vector<std::size_t> parent_;
    std::vector<std::size_t> size_;
};
