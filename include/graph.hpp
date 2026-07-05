#pragma once

#include <unordered_map>
#include <vector>

const double INF = std::numeric_limits<double>::infinity();

// Adjacency list directed weighted graph represenatation:
// source -> destination, weight
typedef std::unordered_map<char, std::vector<std::pair<char, double>>> Adjacency_list;

// TODO:
// * Add more graph representations