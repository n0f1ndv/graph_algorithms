#include <iostream>
#include <algorithm>

#include "algorithms.hpp"

// * Add more algorithms for searching shortest path

char pop_min(std::vector<char> *queue, std::unordered_map<char, double> *dist) {
    char min = (*queue)[0];
    for (int i = 1; i < queue->size(); i++) {
        char key = (*queue)[i];

        if ((*dist)[key] < min)
            min = (*dist)[key];
    }

    queue->erase(std::find(queue->begin(), queue->end(), min));

    return min;
}


void dijkstra(Adjacency_list *graph, std::vector<char> *vertices, char source) {
    std::vector<char> queue = {};
    queue.push_back(source);

    std::unordered_map<char, double> distances;
    for (const auto& v : (*vertices))
        distances[v] = INF;
    distances[source] = 0;

    char min;
    while (queue.size() > 0) {
        min = pop_min(&queue, &distances);
        for (const auto& neigh : (*graph)[min]) {
            if (distances[min] + neigh.second < distances[neigh.first]) {
                distances[neigh.first] = distances[min] + neigh.second;
                queue.push_back(neigh.first);
            }
        }
    }

    for (const auto& [key, value] : distances)
        std::cout << key << ": " << value << "\n";
}