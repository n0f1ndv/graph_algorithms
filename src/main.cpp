#include <iostream>
#include <cstring>

#include "graph.hpp"

// TODO:
// * It works in one case so make some tests
int main(int argc, char* argv[]) {
    if (argc <= 1) {
        std::cout << "Usage:\n" << argv[0] << " <algorithm_name> <starting_node>\n";
        std::cout << "Available algorithms:\ndfs\nbfs\ndijkstra\nbellman-ford\n";
    }
    else {
        Graph graph("data/graph.json");
        std::cout << graph;

        if (strcmp(argv[1], "dfs") == 0) {
            graph.dfs(*argv[2]);
        }
        else if (strcmp(argv[1], "bfs") == 0) {
            graph.bfs(*argv[2]);
        }
        else if (strcmp(argv[1], "dijkstra") == 0) {
            graph.dijkstra(*argv[2]);
        }
        else if (strcmp(argv[1], "bellman-ford") == 0) {
            graph.bellman_ford(*argv[2]);
        }
    }
}