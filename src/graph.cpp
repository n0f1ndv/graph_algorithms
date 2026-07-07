#include <iostream>
#include <iomanip>
#include <algorithm>
#include <queue>

#include "graph.hpp"

Graph::Graph() {
    // TODO:
    // (TOP PRIORITY) It's pain in the ass to type it manually so create a function to input graphs (json/txt input file??)
    // vertices = {'A', 'B', 'C', 'D', 'E'};

    // edges['A'] = {{'C', 2.0}, {'D', 4.0}, {'E', 17.0}};
    // edges['B'] = {{'E', 5.0}};
    // edges['C'] = {{'D', 1.0}};
    // edges['D'] = {{'B', 1.0}};

    vertices = {'S', 'A', 'B', 'C', 'D', 'E'};

    edges['S'] = {{'E', 8.0}, {'A', 10.0}};
    edges['A'] = {{'C', 2.0}};
    edges['B'] = {{'A', 1.0}};
    edges['C'] = {{'B', -2.0}};
    edges['D'] = {{'A', -4.0}, {'C', -1.0}};
    edges['E'] = {{'D', 1.0}};
}

// TODO:
// * Add min-heap data structure so that you can use it as priority queue
void Graph::dijkstra(char source) {
    std::vector<char> queue = {};
    queue.push_back(source);

    std::unordered_map<char, double> distances;
    for (const auto& v : vertices)
        distances[v] = INF;
    distances[source] = 0;

    char min;
    while (queue.size() > 0) {
        min = pop_min(&queue, &distances); // Popped elements are nodes that are the shortest path
        for (const auto& neigh : edges[min]) {
            if (distances[min] + neigh.second < distances[neigh.first]) {
                distances[neigh.first] = distances[min] + neigh.second;
                queue.push_back(neigh.first);
            }
        }
    }

    for (const auto& [key, value] : distances)
        std::cout << key << ": " << value << "\n";
}

void Graph::bellman_ford(char source) {
    std::unordered_map<char, double> distances;
    for (const auto& v : vertices)
        distances[v] = INF;
    distances[source] = 0;

    for (int i = 0; i < vertices.size() - 1; i++) {
        for (const auto& vert : vertices) {
            for (const auto& neigh : edges[vert]) {
                if (distances[vert] + neigh.second < distances[neigh.first] && distances[vert] != INF) {
                    distances[neigh.first] = distances[vert] + neigh.second;
                }
            }
        }
    }

    for (const auto& [key, value] : distances)
        std::cout << key << ": " << value << "\n";
}

void Graph::bfs(char source) {
    std::queue<char> q;
    q.push(source);

    std::unordered_map<char, bool> visited;

    while (!q.empty()) {
        char v = q.front();
        std::cout << v << " ";

        q.pop();
        visited[v] = true;

        for (const auto& neigh : edges[v]) {
            if (visited[neigh.first] == false) {
                visited[neigh.first] = true;
                q.push(neigh.first);
            }
        }
    }
    std::cout << "\n";
}

void Graph::rec_dfs(std::unordered_map<char, bool> *visited, char source) {
    (*visited)[source] = true;
    std::cout << source;

    for (const auto& neigh : edges[source]) {
        if ((*visited)[neigh.first] == false) {
            rec_dfs(visited, neigh.first);
        }
    }
}

void Graph::dfs(char source) {
    std::unordered_map<char, bool> visited;
    rec_dfs(&visited, source);

    std::cout << "\n";
}

std::ostream& operator<<(std::ostream& out, const Graph& graph) {
    out << std::fixed << std::showpoint << std::setprecision(1);

    for (int i = 0; i < 50; i++)
        std::cout << "-";
    std::cout << "\n";

    for (const auto& [vert, neighs] : graph.edges) {
        for (const auto& n : neighs) {
            out <<  vert << " -\t" << n.second << "\t-> " << n.first << "\n";
        }
    }

    for (int i = 0; i < 50; i++)
        std::cout << "-";
    std::cout << "\n";

    return out;
}

char Graph::pop_min(std::vector<char> *queue, std::unordered_map<char, double> *dist) {
    char min = (*queue)[0];
    for (int i = 1; i < queue->size(); i++) {
        char key = (*queue)[i];

        if ((*dist)[key] < min)
            min = (*dist)[key];
    }

    queue->erase(std::find(queue->begin(), queue->end(), min));

    return min;
}