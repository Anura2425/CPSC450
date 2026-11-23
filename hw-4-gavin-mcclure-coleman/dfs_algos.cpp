// FILE: dfs_algos.cpp
// NAME: Gavin McClure-Coleman
// DATE: Fall, 2026
// DESC: Function definitions for the DFS-based graph algorithms.

#include <algorithm>
#include <stack>
#include "dfs_algos.h"


// Helper that returns the elements of s in decreasing order.
std::vector<int> reversed(const std::set<int>& s)
{
  return std::vector<int>(s.rbegin(), s.rend());
}

std::map<int,int> dfs_recursive(const AdjList& g, int s)
{
  if (!g.has_vertex(s))
    return {};
  
  std::vector<bool> visited(g.vertex_count(), false);
  std::map<int, int> parent;
  parent[s] = -1;
  dfs_visit(g, s, visited, parent);
  return parent;
}

void dfs_visit(const AdjList& g, int x, std::vector<bool>& visited,
               std::map<int,int>& parent)
{
  visited[x] = true;
  for (int y : g.out(x)){
    if (!visited[y]) {
      parent[y] = x;
      dfs_visit(g, y, visited, parent);
    }
  }
}

std::map<int,int> dfs_iterative(const AdjList& g, int s)
{
  if (!g.has_vertex(s))
    return {};

  int n = g.vertex_count();
  std::vector<bool> visited(n, false);
  std::map<int, int> parent;

  std::stack<std::pair<int,int>> stack;
  stack.push({s, -1});

  while (!stack.empty()){
    auto [x, p] = stack.top();
    stack.pop();

    if (visited[x])
      continue;
    
    visited[x] = true;
    parent[x] = p;

    for (int y : reversed(g.out(x))) {
      if (!visited[y]){
        stack.push({y, x});
      }
    }
  }
  return parent;
}

bool has_cycle(const AdjList& g)
{
  int n = g.vertex_count();
  // 0 = unvisited, 1 = visiting, 2 = complete
  std::vector<int> state(n, 0);
  for (int start = 0; start < n; ++start){
    if (state[start] != 0){
      continue;
    }
    
    std::stack<std::pair<int,bool>> stack;
    stack.push({start, false});

    while (!stack.empty()){
      auto [x, is_exit] = stack.top();
      stack.pop();

      if(is_exit) {
        state[x] = 2;
        continue;
      }

      if (state[x] == 1)
        return true;
      
      if (state[x] == 2)
        continue;

      state[x] = 1;
      stack.push({x, true});

      for (int y : reversed(g.out(x))) {
        if (state[y] == 1)
          return true;
        if (state[y] == 0)
          stack.push({y, false});
      }
    }
  }
  return false;
}

bool is_bipartite(const AdjList& g)
{
  int n = g.vertex_count();
  std::vector<int> color(n, -1);

  for (int start = 0; start < n; ++start){
    if (color[start] != -1)
      continue;
    
    color[start] = 0;
    std::stack<int> stack;
    stack.push(start);

    while (!stack.empty()) {
      int x = stack.top();
      stack.pop();

      for (int y : g.adj(x)) {
        if (color[y] == -1){
          color[y] = 1 - color[x];
          stack.push(y);
        } else if (color[y] == color[x]){
          return false;
        }
      }
    }
  }
  return true;
}

std::vector<int> topological_sort(const AdjList& g)
{
  int n = g.vertex_count();
  // 0 = unvisited, 1 = visiting, 2 = complete
  std::vector<int> state(n, 0);
  std::vector<int> post_order;

  for(int start = 0; start < n; ++start){
    if (state[start] != 0)
      continue;
    
    std::stack<std::pair<int, bool>> stack;
    stack.push({start, false});

    while (!stack.empty()) {
      auto [x, is_exit] = stack.top();
      stack.pop();

      if (is_exit) {
        if (state[x] != 2) {
          state[x] = 2;
          post_order.push_back(x);
        }
        continue;
      }
      if (state[x] == 1)
        return {};
      
      if (state[x] == 2)
        continue;

      state[x] = 1;
      stack.push({x, true});

      for (int y : reversed(g.out(x))) {
        if (state[y] == 1)
          return {};
        if (state[y] == 0)
          stack.push({y, false});
      }
    }
  }

  std::reverse(post_order.begin(), post_order.end());
  return post_order;
}

std::set<std::set<int>> strongly_connected_components(const AdjList& g)
{
  int n = g.vertex_count();

  // first pass: full-dfs on G^R to get the dead end
  std::vector<int> state(n, 0);
  std::stack<int> finish_stack;

  for (int start = 0; start < n; ++start){
    if (state[start] != 0)
      continue;
    
    std::stack<std::pair<int, bool>> stk;
    stk.push({start, false});

    while (!stk.empty()) {
      auto [x, is_exit] = stk.top();
      stk.pop();

      if (is_exit){
        if (state[x] != 2) {
          state[x] = 2;
          finish_stack.push(x);
        }
        continue;
      }
      if (state[x] == 2)
        continue;
      
      state[x] = 1;
      stk.push({x, true});

      for (int y: reversed(g.in(x))) {
        if(state[y] == 0)
          stk.push({y, false});
      }
    }
  }

  // second pass: full-dfs on G in reverse finish order
  std::vector<bool> visited(n, false);
  std::set<std::set<int>> sccs;

  while (!finish_stack.empty()){
    int start = finish_stack.top();
    finish_stack.pop();
    if (visited[start])
      continue;

    std::set<int> component;
    std::stack<int> stack;
    stack.push(start);
    visited[start] = true;

    while (!stack.empty()){
      int x = stack.top();
      stack.pop();
      component.insert(x);

      for (int y : reversed(g.out(x))){
        if (!visited[y]){
          visited[y] = true;
          stack.push(y);
        }
      }
    }
    sccs.insert(std::move(component));
  }
  return sccs;
}
