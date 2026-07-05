#include <iostream>
#include <vector>
#include <unordered_map>
#include <map>
#include <algorithm>

typedef std::unordered_map<char, std::vector<std::pair<char, double>>> Adjacency_list;

const double INF = std::numeric_limits<double>::infinity();

void dijkstra(Adjacency_list *graph, std::vector<char> *vertices, char source);
char pop_min(std::vector<char> *queue, std::map<char, double> *dist);

// TODO:
// * It works in one case so make some tests
// * Create algorithm class
// * Add more algorithms for searching shortest path
int main() {
    // Adjacency list directed weighted graph represenatation:
    // source -> destination, weight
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

char pop_min(std::vector<char> *queue, std::map<char, double> *dist) {
    char min = (*queue)[0];
    for (int i = 1; i < queue->size(); i++) {
        char key = (*queue)[i];

        if ((*dist)[key] < min)
            min = (*dist)[key];
    }

    queue->erase(std::find(queue->begin(), queue->end(), min));

    return min;
}

// Bonus points from implementing min-heap ;)
// Min-heap will be more elegant (and more efficient) than queue with find_min fucntion;
void dijkstra(Adjacency_list *graph, std::vector<char> *vertices, char source) {
    std::vector<char> queue = {};
    queue.push_back(source);

    std::map<char, double> distances;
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
