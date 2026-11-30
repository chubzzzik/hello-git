#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "Kruskal/Kruskal.h"
#include "Parsing/Parsing.h"
#include "MergeSort/MergeSort.h"

int main(int argc, char* argv[]) {
    std::string path;
    if (argc > 1) {
        path = argv[1];
    } else {
        std::cout << "Введите имя входного файла: ";
        std::getline(std::cin, path);
    }

    try {
        GraphInput graph = readGraph(path);
        MstResult mst = kruskal(graph.matrix);

        if (mst.edges.size() + 1 < graph.names.size()) {
            std::cerr << "Внимание: граф несвязный, построен остовный лес.\n";
        }

        // переводим рёбра в пары имён (внутри пары меньшее имя первым)
        std::vector<std::pair<std::string, std::string>> namedEdges;
        namedEdges.reserve(mst.edges.size());
        for (const Edge& e : mst.edges) {
            std::string a = graph.names[e.u];
            std::string b = graph.names[e.v];
            if (b < a) {
                std::swap(a, b);
            }
            namedEdges.push_back({a, b});
        }

        mergeSort(namedEdges);

        for (const auto& [a, b] : namedEdges) {
            std::cout << a << ' ' << b << '\n';
        }
        std::cout << mst.totalWeight << '\n';
    } catch (const std::exception& ex) {
        std::cerr << "Ошибка: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
