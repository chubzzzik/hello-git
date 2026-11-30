#pragma once

#include <cstddef>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "../GraphStorages/AdjacencyMatrix.h"

// результат чтения файла
struct GraphInput {
    std::vector<std::string> names;
    AdjacencyMatrix matrix;
};

// читаем по формату из ТЗ
inline GraphInput readGraph(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        throw std::runtime_error("Не удалось открыть файл: " + path);
    }

    GraphInput graph;

    // читаем первую строку 
    std::string header;
    if (!std::getline(in, header)) {
        throw std::runtime_error("Пустой входной файл");
    }
    std::istringstream namesStream(header);
    std::string name;
    while (namesStream >> name) {
        graph.names.push_back(name);
    }

    const std::size_t n = graph.names.size();
    if (n == 0) {
        throw std::runtime_error("В первой строке нет имён вершин");
    }
    if (n > 50) {
        throw std::runtime_error("Число вершин превышает 50");
    }

    // читаем матрицу
    graph.matrix.assign(n, std::vector<int>(n, 0));
    for (std::size_t u = 0; u < n; ++u) {
        for (std::size_t v = 0; v < n; ++v) {
            if (!(in >> graph.matrix[u][v])) {
                throw std::runtime_error("Матрица смежности неполная или содержит не числа");
            }
            const int w = graph.matrix[u][v];
            if (w < 0 || w > 1023) {
                throw std::runtime_error("Вес ребра вне диапазона 0..1023");
            }
        }
    }

    return graph;
}
