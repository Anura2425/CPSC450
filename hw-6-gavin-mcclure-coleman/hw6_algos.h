// FILE: hw6_algos.h
// NAME: S. Bowers
// DATE: Fall, 2026
// DESC: Minimum spanning tree and 0-1 knapsack functions.

#ifndef HW6_ALGOS_H
#define HW6_ALGOS_H

#include <map>
#include <set>
#include <tuple>
#include <utility>
#include <vector>
#include "adj_list.h"

//----------------------------------------------------------------------
// Minimum spanning trees
//----------------------------------------------------------------------

// A value for each edge (x, y), such as its weight.
using EdgeMap = std::map<std::pair<int,int>, int>;

// A weighted undirected graph. Each edge between x and y is stored as
// both (x, y) and (y, x), with the same weight.
struct WeightedGraph {
  AdjList graph;
  EdgeMap weight;
};

// Returns the edges of a minimum spanning tree of g, starting from
// vertex 0 (Prim), each as (x, y) with x < y. Assumes g is connected.
std::set<std::pair<int,int>> prim_mst(const WeightedGraph& g);

// Returns each edge of g once as (weight, x, y) with x < y, sorted by
// weight, then x, then y.
std::vector<std::tuple<int,int,int>> sorted_edges(const WeightedGraph& g);

// Returns true if there is a path between x and y in g, ignoring edge
// directions. Used by kruskal_mst to check whether adding the edge
// (x, y) would make a cycle.
bool connected(const AdjList& g, int x, int y);

// Returns the edges of a minimum spanning tree of g (Kruskal), each as
// (x, y) with x < y. Assumes g is connected.
std::set<std::pair<int,int>> kruskal_mst(const WeightedGraph& g);

//----------------------------------------------------------------------
// Dynamic programming
//----------------------------------------------------------------------

// A 2-D array of subproblem solutions.
using Table = std::vector<std::vector<int>>;

// Returns the knapsack table A, where A[i][w] is the max value of the
// first i items with capacity w. Item i in the table is values[i-1]
// and weights[i-1]. Assumes values and weights have the same size,
// their entries are positive, and capacity is at least 0.
Table knapsack(const std::vector<int>& values,
               const std::vector<int>& weights, int capacity);

// Returns the items of a max-value knapsack, as indexes into weights,
// found from the table A. Assumes A is the table from knapsack for
// these weights.
std::set<int> knapsack_items(const Table& A, const std::vector<int>& weights);

#endif
