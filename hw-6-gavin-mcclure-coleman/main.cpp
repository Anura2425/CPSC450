// FILE: main.cpp
// NAME: S. Bowers
// DATE: Fall, 2026
// DESC: Reads a graph or a set of items from a text file and prints
//       the result for one of the HW-6 algorithms.
//       Usage: ./hw6 <prim|kruskal|knapsack> <file>

#include <fstream>
#include <iomanip>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
#include "adj_list.h"
#include "hw6_algos.h"

// Reads a graph file where the first line is the number of vertices
// n, and each other line is an undirected edge "x y w", where w is the
// edge's weight.
WeightedGraph read_graph(const std::string& filename)
{
  std::ifstream in(filename);
  std::string line;
  std::getline(in, line);
  WeightedGraph g{AdjList(std::stoi(line)), {}};
  while (std::getline(in, line)) {
    std::istringstream words(line);
    int x, y, w;
    if (!(words >> x >> y >> w))
      continue;
    g.graph.add_edge(x, y);
    g.graph.add_edge(y, x);
    g.weight[{x, y}] = w;
    g.weight[{y, x}] = w;
  }
  return g;
}

// Reads an items file where the first line is the capacity, and each
// other line is an item "v w", where v is the item's value and w is
// its weight.
int read_items(const std::string& filename, std::vector<int>& values,
               std::vector<int>& weights)
{
  std::ifstream in(filename);
  std::string line;
  std::getline(in, line);
  int capacity = std::stoi(line);
  while (std::getline(in, line)) {
    std::istringstream words(line);
    int v, w;
    if (!(words >> v >> w))
      continue;
    values.push_back(v);
    weights.push_back(w);
  }
  return capacity;
}

// Prints the edges of a tree of g and their total weight.
void print_tree(const WeightedGraph& g,
                const std::set<std::pair<int,int>>& tree)
{
  int total = 0;
  for (auto [x, y] : tree) {
    std::cout << "  " << x << " -- " << y << ": " << g.weight.at({x, y})
              << "\n";
    total += g.weight.at({x, y});
  }
  std::cout << "total weight: " << total << "\n";
}

int main(int argc, char* argv[])
{
  if (argc != 3) {
    std::cerr << "usage: " << argv[0] << " <prim|kruskal|knapsack> <file>\n";
    return 1;
  }
  std::string problem = argv[1];
  if (!std::ifstream(argv[2])) {
    std::cerr << "error: cannot open " << argv[2] << "\n";
    return 1;
  }

  if (problem == "prim" or problem == "kruskal") {
    WeightedGraph g = read_graph(argv[2]);
    std::cout << "vertices: " << g.graph.vertex_count() << ", edges: "
              << g.graph.edge_count() / 2 << "\n";
    std::set<std::pair<int,int>> tree;
    if (problem == "prim")
      tree = prim_mst(g);
    else
      tree = kruskal_mst(g);
    std::cout << problem << "_mst: " << tree.size() << " edges\n";
    print_tree(g, tree);
    if (int(tree.size()) < g.graph.vertex_count() - 1)
      std::cout << "warning: the graph is not connected (the result is not "
                << "a spanning tree)\n";
  }
  else if (problem == "knapsack") {
    std::vector<int> values;
    std::vector<int> weights;
    int capacity = read_items(argv[2], values, weights);
    std::cout << "items: " << values.size() << ", capacity: " << capacity
              << "\n";
    Table A = knapsack(values, weights, capacity);
    std::cout << "knapsack table (row i, column w):\n";
    for (size_t i = 0; i < A.size(); ++i) {
      std::cout << "  " << std::setw(2) << i << ":";
      for (int value : A[i])
        std::cout << " " << std::setw(3) << value;
      std::cout << "\n";
    }
    std::set<int> items = knapsack_items(A, weights);
    std::cout << "knapsack_items (numbered from 1):\n";
    int total_value = 0;
    int total_weight = 0;
    for (int j : items) {
      std::cout << "  item " << j + 1 << " (value " << values[j]
                << ", weight " << weights[j] << ")\n";
      total_value += values[j];
      total_weight += weights[j];
    }
    std::cout << "total value: " << total_value << ", total weight: "
              << total_weight << "\n";
  }
  else {
    std::cerr << "error: unknown problem " << problem << "\n";
    return 1;
  }
}
