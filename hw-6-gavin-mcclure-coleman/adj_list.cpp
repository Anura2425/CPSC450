// FILE: adj_list.cpp
// NAME: Gavin McClure-Coleman
// DATE: Fall, 2026
// DESC: Function definitions for the AdjList class.

#include <stdexcept>
#include "adj_list.h"

AdjList::AdjList(int n)
{
  // check n before sizing the vectors
  if (n < 1)
    throw std::invalid_argument("AdjList: n must be at least 1");
  num_vertices = n;
  num_edges = 0;
  // one empty set of neighbors for each vertex
  out_edges.resize(n);
  in_edges.resize(n);
}

void AdjList::add_edge(int x, int y)
{
  // do nothing in both cases referenced in the .h file
  if (!has_vertex(x) || !has_vertex(y))
    return;
  if (has_edge(x,y))
    return;
  
  out_edges[x].insert(y);
  in_edges[y].insert(x);
  ++num_edges;
}

void AdjList::remove_edge(int x, int y)
{
  // same as add_edge
  if (!has_vertex(x) || !has_vertex(y))
    return;
  if (!has_edge(x,y))
    return;

  out_edges[x].erase(y);
  in_edges[y].erase(x);
  --num_edges;
}

bool AdjList::has_edge(int x, int y) const
{
  // return false if no vertices at all
  if (!has_vertex(x) || !has_vertex(y))
    return false;
  return out_edges[x].count(y) > 0;
}

bool AdjList::has_vertex(int x) const
{
  return x >= 0 && x < num_vertices;
}

std::set<int> AdjList::out(int x) const
{
  if (!has_vertex(x))
    return {};
  return out_edges[x];
}

std::set<int> AdjList::in(int x) const
{
  if (!has_vertex(x))
    return {};
  return in_edges[x];
}

std::set<int> AdjList::adj(int x) const
{
  if (!has_vertex(x))
    return {};
  std::set<int> neighbors = out_edges[x];
  neighbors.insert(in_edges[x].begin(), in_edges[x].end());
  return neighbors;
}

int AdjList::vertex_count() const
{
  return num_vertices;
}

int AdjList::edge_count() const
{
  return num_edges;
}
