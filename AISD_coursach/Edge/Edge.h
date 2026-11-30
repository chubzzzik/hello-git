#pragma once

#include<cstddef>

struct Edge{
    size_t u;
    size_t v;
    int weight;

    bool operator<(const Edge& other) const{
        return this->weight < other.weight;
    }
};
