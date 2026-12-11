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
          int w = g.weight.at({u, v});
          std::pair<int, int> candidate = {std::min(u, v), std::max(u, v)};
          if (!has_best || w < best_weight || (w == best_weight && candidate < best_edge)){
            has_best = true;
            best_weight = w;
            best_edge = candidate;
            next_vertex = v;
          }
        }
      }
    }
    if (!has_best || next_vertex == -1){
      break;
    }
    x.insert(next_vertex);
    T.insert(best_edge);
  }

  return T;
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
  if (!g.has_vertex(x) || !g.has_vertex(y)){
    return false;
  }
  if (x == y) {
    return true;
  }

  int n = g.vertex_count();
  std::vector<bool> visited(n, false);
  std::queue<int> q;
  visited[x] = true;
  q.push(x);

  while (!q.empty()){
    int curr = q.front();
    q.pop();
    for(int nxt : g.adj(curr)){
      if (nxt == y){
        return true;
      }
      if (!visited[nxt]){
        visited[nxt] = true;
        q.push(nxt);
      }
    }
  }
  return false;
}

std::set<std::pair<int,int>> kruskal_mst(const WeightedGraph& g)
{
  int n = g.graph.vertex_count();
  if (n <= 1){
    return {};
  }
  
  AdjList mst_graph(n);
  std::set<std::pair<int,int>> T;
  auto edges = sorted_edges(g);

  for (const auto& edge : edges){
    int x = std::get<1>(edge);
    int y = std::get<2>(edge);
    if (!connected(mst_graph, x, y)){
      mst_graph.add_edge(x, y);
      mst_graph.add_edge(y, x);
      T.insert({std::min(x,y), std::max(x,y)});
      if (static_cast<int>(T.size()) == n - 1) {
        break;
      }
    }
  }

  return T;
} 

//----------------------------------------------------------------------
// Dynamic programming
//----------------------------------------------------------------------

Table knapsack(const std::vector<int>& values,
               const std::vector<int>& weights, int capacity)
{
  int n = static_cast<int>(weights.size());
  if (capacity < 0) {
    return {};
  }
  
  Table A(n + 1, std::vector<int>(capacity + 1, 0));

  for (int i = 1; i <= n; ++i){
    int val = values[i - 1];
    int wt = weights[i - 1];
    for (int w = 0; w <= capacity; ++w){
      int without = A[i-1][w];
      if (wt <= w){
        int with = val + A[i-1][w -wt];
        A[i][w] = std::max(without, with);
      } else {
        A[i][w] = without;
      }
    }
  }
  return A;
}

std::set<int> knapsack_items(const Table& A, const std::vector<int>& weights)
{
  std::set<int> picked;
  if (A.empty() || A[0].empty() || weights.empty()){
    return picked;
  }
  
  int n = weights.size();
  int i = std::min(n, static_cast<int>(A.size()) - 1);
  int w = (A[0].size()) - 1;

  while (i > 0 && w >= 0){
    if (A[i][w] != A[i-1][w]){
      int idx = i - 1;
      picked.insert(idx);
      w -= weights[idx];
    }
    --i;
  }
  
  return picked;
}
