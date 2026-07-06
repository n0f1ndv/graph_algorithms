#include <iostream>

#include "graph.hpp"

// TODO:
// * It works in one case so make some tests
int main() {
    Graph graph = Graph();

    std::cout << graph;

    // graph.dijkstra('A');
    graph.bellman_ford('S');
}