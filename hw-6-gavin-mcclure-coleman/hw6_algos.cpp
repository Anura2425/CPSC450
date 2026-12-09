// FILE: hw6_algos.cpp
// NAME: Gavin McClure-Coleman
// DATE: Fall, 2026
// DESC: Function definitions for the minimum spanning tree and 0-1
//       knapsack functions.

#include <algorithm>
#include <queue>
#include "hw6_algos.h"

//----------------------------------------------------------------------
// Minimum spanning trees
//----------------------------------------------------------------------

std::set<std::pair<int,int>> prim_mst(const WeightedGraph& g)
{
  int n = g.graph.vertex_count();
  if (n <= 1){
    return {};
  }

  int s = 0; // arbitrary starting vertex
  std::set<int> x = {s};
  std::set<std::pair<int,int>> T;

  while(static_cast<int>(x.size()) < n){
    bool has_best = false;
    int best_weight = 0;
    std::pair<int, int> best_edge = {0, 0};
    int next_vertex = -1;

    for (int u : x){
      for (int v : g.graph.adj(u)){
        if (x.find(v) == x.end()){
          auto iter = g.weight.find({u, v});
          if (){

          }
        }
      }
    }
  }


  return {};
}

std::vector<std::tuple<int,int,int>> sorted_edges(const WeightedGraph& g)
{
  std::vector<std::tuple<int,int,int>> edges;
  for (int x = 0; x < g.graph.vertex_count(); ++x)
    for (int y : g.graph.out(x))
      if (x < y)
        edges.push_back({g.weight.at({x, y}), x, y});
  std::sort(edges.begin(), edges.end());
  return edges;
}

bool connected(const AdjList& g, int x, int y)
{
  // TODO
  return false;
}

std::set<std::pair<int,int>> kruskal_mst(const WeightedGraph& g)
{
  // TODO
  return {};
}

//----------------------------------------------------------------------
// Dynamic programming
//----------------------------------------------------------------------

Table knapsack(const std::vector<int>& values,
               const std::vector<int>& weights, int capacity)
{
  // TODO
  return {};
}

std::set<int> knapsack_items(const Table& A, const std::vector<int>& weights)
{
  // TODO
  return {};
}
