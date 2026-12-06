// FILE: graph_algos.h
// NAME: S. Bowers
// DATE: Fall, 2026
// DESC: Transitive reduction, Euler path, and max flow functions.

#ifndef GRAPH_ALGOS_H
#define GRAPH_ALGOS_H

#include <map>
#include <set>
#include <utility>
#include <vector>
#include "adj_list.h"
#include "dfs_algos.h"

//----------------------------------------------------------------------
// Transitive reduction
//----------------------------------------------------------------------

// Returns true if y is reachable from x in g. Each vertex is
// reachable from itself.
bool reachable(const AdjList& g, int x, int y);

// Returns an irreducible kernel of g. Tries the edges in increasing
// order of x, then y.
AdjList irreducible_kernel(const AdjList& g);

// Returns ids, where ids[v] is the number of the component that
// contains vertex v. The components are numbered 0, 1, 2, ... in the
// order they appear in components (by smallest vertex). For example,
// {{0,2},{1},{3,4}} gives [0, 1, 0, 2, 2].
std::vector<int> component_ids(const std::set<std::set<int>>& components);

// Returns the condensation of g, with one vertex per component id.
AdjList condensation(const AdjList& g, const std::vector<int>& ids);

// Returns a transitive reduction of g.
AdjList transitive_reduction(const AdjList& g);

//----------------------------------------------------------------------
// Euler paths
//----------------------------------------------------------------------

// Returns an Euler path of g as a sequence of vertices, or an empty
// vector if g has no edges or no Euler path.
std::vector<int> euler_path(const AdjList& g);

//----------------------------------------------------------------------
// Max flow
//----------------------------------------------------------------------

// A value for each edge (x, y), such as its capacity or its flow.
using EdgeMap = std::map<std::pair<int,int>, int>;

// A flow network: a graph and the capacity of each of its edges.
struct Network {
  AdjList graph;
  EdgeMap capacity;
};

// Returns the residual network of network for the given flow.
Network residual_network(const Network& network, const EdgeMap& flow);

// Returns a shortest path from s to t in g as a sequence of vertices,
// or an empty vector if t is not reachable from s.
std::vector<int> shortest_path(const AdjList& g, int s, int t);

// Returns a maximum flow from s to t (Edmonds-Karp).
EdgeMap max_flow(const Network& network, int s, int t);

// Returns the value of the flow (the total flow out of s).
int flow_value(const AdjList& g, const EdgeMap& flow, int s);

#endif
