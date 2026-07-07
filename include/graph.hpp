#pragma once

#include <unordered_map>
#include <vector>
#include <string>

const double INF = std::numeric_limits<double>::infinity();

// TODO:
// * Add more graph representations (matrix, edge list)
// Adjacency list directed weighted graph represenatation:
// source -> destination, weight
typedef std::unordered_map<char, std::vector<std::pair<char, double>>> adjacency_list;

class Graph {
public:
    Graph(std::string path);    

    void dijkstra(char source);
    void bellman_ford(char source);
    void bfs(char source);
    void dfs(char source);

    friend std::ostream& operator<<(std::ostream& out, const Graph& graph);

private:
    adjacency_list edges;
    std::vector<char> vertices;

    void rec_dfs(std::unordered_map<char, bool> *visited, char source);
    char pop_min(std::vector<char> *queue, std::unordered_map<char, double> *dist);
};