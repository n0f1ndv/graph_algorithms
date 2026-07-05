#include <iostream>
#include <vector>
#include <unordered_map>
#include <map>

#include "algorithms.hpp"
#include "graph.hpp"


// TODO:
// * It works in one case so make some tests
int main() {
    Adjacency_list graph;

    std::vector<char> vertices = {'A', 'B', 'C', 'D', 'E'};

    graph['A'] = {{'C', 2.0}, {'D', 4.0}, {'E', 17.0}};
    graph['B'] = {{'E', 5.0}};
    graph['C'] = {{'D', 1.0}};
    graph['D'] = {{'B', 1.0}};

    for (const auto& vert : vertices)
        for (const auto& edge : graph[vert])
            std::cout << "A -> " << edge.first << ", " << edge.second << "\n"; 

    for (int i = 0; i < 50; i++)
        std::cout << "=";
    std::cout << "\n";

    dijkstra(&graph, &vertices, 'A');
}
