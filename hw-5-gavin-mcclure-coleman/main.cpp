// FILE: main.cpp
// NAME: S. Bowers
// DATE: Fall, 2026
// DESC: Reads a graph from a text file and prints the result for one of
//       the HW-5 algorithms. Usage: ./hw5 <reduction|euler|flow> <file>

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "adj_list.h"
#include "graph_algos.h"

// Reads a graph file where the first line is the number of vertices
// n, and each other line is an edge "x y" or "x y c", where c is the
// edge's capacity (1 if not given).
Network read_network(const std::string& filename)
{
  std::ifstream in(filename);
  std::string line;
  std::getline(in, line);
  Network network{AdjList(std::stoi(line)), {}};
  while (std::getline(in, line)) {
    std::istringstream words(line);
    int x, y, c;
    if (!(words >> x >> y))
      continue;
    if (!(words >> c))
      c = 1;
    network.graph.add_edge(x, y);
    network.capacity[{x, y}] = c;
  }
  return network;
}

// Returns a vertex sequence as text, for example [0, 2, 1].
std::string path_str(const std::vector<int>& path)
{
  std::string s = "[";
  for (int x : path) {
    if (s.size() > 1)
      s += ", ";
    s += std::to_string(x);
  }
  return s + "]";
}

int main(int argc, char* argv[])
{
  if (argc != 3) {
    std::cerr << "usage: " << argv[0] << " <reduction|euler|flow> <file>\n";
    return 1;
  }
  std::string problem = argv[1];
  Network network = read_network(argv[2]);
  const AdjList& g = network.graph;
  std::cout << "vertices: " << g.vertex_count() << ", edges: "
            << g.edge_count() << "\n";

  if (problem == "reduction") {
    AdjList r = transitive_reduction(g);
    std::cout << "transitive_reduction: " << r.edge_count() << " edges\n";
    for (int x = 0; x < r.vertex_count(); ++x)
      for (int y : r.out(x))
        std::cout << "  " << x << " -> " << y << "\n";
  }
  else if (problem == "euler") {
    std::vector<int> path = euler_path(g);
    std::cout << "euler_path: ";
    if (path.empty())
      std::cout << "none\n";
    else
      std::cout << path_str(path) << "\n";
  }
  else if (problem == "flow") {
    int s = 0;
    int t = g.vertex_count() - 1;
    EdgeMap flow = max_flow(network, s, t);
    std::cout << "max_flow from " << s << " to " << t << ": "
              << flow_value(g, flow, s) << "\n";
    for (int x = 0; x < g.vertex_count(); ++x)
      for (int y : g.out(x))
        std::cout << "  " << x << " -> " << y << ": " << flow.at({x, y})
                  << "/" << network.capacity.at({x, y}) << "\n";
  }
  else {
    std::cerr << "error: unknown problem " << problem << "\n";
    return 1;
  }
}
