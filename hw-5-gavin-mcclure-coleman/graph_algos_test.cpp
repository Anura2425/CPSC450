// FILE: graph_algos_test.cpp
// NAME: S. Bowers
// DATE: Fall, 2026
// DESC: Unit tests for the transitive reduction, Euler path, and max
//       flow functions.

#include <set>
#include <tuple>
#include <utility>
#include <vector>
#include "doctest.h"
#include "adj_list.h"
#include "graph_algos.h"

// Returns a graph with n vertices and the given edges.
AdjList make_graph(int n, const std::vector<std::pair<int,int>>& edges)
{
  AdjList g(n);
  for (auto [x, y] : edges)
    g.add_edge(x, y);
  return g;
}

// Returns a network with n vertices and the given edges (x, y, c) for
// c the capacity of edge (x, y).
Network make_network(int n, const std::vector<std::tuple<int,int,int>>& edges)
{
  Network network{AdjList(n), {}};
  for (auto [x, y, c] : edges) {
    network.graph.add_edge(x, y);
    network.capacity[{x, y}] = c;
  }
  return network;
}

// Returns each pair (x, y) such that y is reachable from x in g.
std::set<std::pair<int,int>> closure(const AdjList& g)
{
  std::set<std::pair<int,int>> pairs;
  for (int x = 0; x < g.vertex_count(); ++x)
    pairs.insert({x, x});
  bool changed = true;
  while (changed) {
    changed = false;
    for (auto [x, y] : std::set<std::pair<int,int>>(pairs))
      for (int z : g.out(y))
        if (pairs.insert({x, z}).second)
          changed = true;
  }
  return pairs;
}

// Returns true if path uses each edge of g exactly once.
bool is_euler_path(const AdjList& g, const std::vector<int>& path)
{
  if ((int)path.size() != g.edge_count() + 1)
    return false;
  std::set<std::pair<int,int>> used;
  for (size_t i = 0; i + 1 < path.size(); ++i) {
    int x = path[i];
    int y = path[i + 1];
    if (!g.has_edge(x, y) or used.count({x, y}) > 0)
      return false;
    used.insert({x, y});
  }
  return true;
}

// Returns true if flow has a value for each edge of the network (and
// no other entries), each value is within the edge's capacity, and
// flow into equals flow out of each vertex other than s and t.
bool is_valid_flow(const Network& network, const EdgeMap& flow, int s,
                   int t)
{
  const AdjList& g = network.graph;
  const EdgeMap& capacity = network.capacity;
  if (flow.size() != size_t(g.edge_count()))
    return false;
  for (int x = 0; x < g.vertex_count(); ++x) {
    for (int y : g.out(x)) {
      if (flow.count({x, y}) == 0)
        return false;
      int f = flow.at({x, y});
      if (f < 0 or f > capacity.at({x, y}))
        return false;
    }
  }
  for (int x = 0; x < g.vertex_count(); ++x) {
    if (x == s or x == t)
      continue;
    int in = 0;
    int out = 0;
    for (int w : g.in(x))
      in += flow.at({w, x});
    for (int y : g.out(x))
      out += flow.at({x, y});
    if (in != out)
      return false;
  }
  return true;
}

//----------------------------------------------------------------------
// reachable
//----------------------------------------------------------------------

TEST_CASE("reachable: each vertex is reachable from itself")
{
  AdjList g(3);
  for (int x = 0; x < 3; ++x)
    CHECK(reachable(g, x, x));
  CHECK_FALSE(reachable(g, 0, 1));
}

TEST_CASE("reachable: follows edge direction")
{
  AdjList g = make_graph(2, {{0, 1}});
  CHECK(reachable(g, 0, 1));
  CHECK_FALSE(reachable(g, 1, 0));
}

TEST_CASE("reachable: longer path examples")
{
  AdjList g = make_graph(5, {{0, 1}, {1, 2}, {2, 3}, {4, 3}});
  CHECK(reachable(g, 0, 3));
  CHECK(reachable(g, 1, 3));
  CHECK_FALSE(reachable(g, 0, 4));
  CHECK_FALSE(reachable(g, 3, 0));
}

//----------------------------------------------------------------------
// irreducible_kernel
//----------------------------------------------------------------------

TEST_CASE("irreducible_kernel: graph with no edges")
{
  AdjList k = irreducible_kernel(AdjList(3));
  CHECK(k.vertex_count() == 3);
  CHECK(k.edge_count() == 0);
}

TEST_CASE("irreducible_kernel: removes a transitive edge")
{
  AdjList k = irreducible_kernel(make_graph(3, {{0, 1}, {1, 2}, {0, 2}}));
  CHECK(k.vertex_count() == 3);
  CHECK(k.edge_count() == 2);
  CHECK(k.has_edge(0, 1));
  CHECK(k.has_edge(1, 2));
}

TEST_CASE("irreducible_kernel: removes self-loops")
{
  AdjList k = irreducible_kernel(make_graph(2, {{0, 0}, {0, 1}, {1, 1}}));
  CHECK(k.edge_count() == 1);
  CHECK(k.has_edge(0, 1));
}

TEST_CASE("irreducible_kernel: keeps the edges of a cycle")
{
  AdjList k = irreducible_kernel(make_graph(3, {{0, 1}, {1, 2}, {2, 0}}));
  CHECK(k.edge_count() == 3);
}

TEST_CASE("irreducible_kernel: tries edges in increasing order")
{
  AdjList k = irreducible_kernel(make_graph(3, {{0, 1}, {0, 2}, {1, 0},
                                                {1, 2}, {2, 0}, {2, 1}}));
  CHECK(k.edge_count() == 4);
  CHECK(k.has_edge(0, 2));
  CHECK(k.has_edge(1, 2));
  CHECK(k.has_edge(2, 0));
  CHECK(k.has_edge(2, 1));
}

TEST_CASE("irreducible_kernel: a larger DAG example")
{
  AdjList g = make_graph(6, {{0, 1}, {0, 2}, {0, 3}, {1, 3}, {2, 3},
                             {3, 4}, {1, 4}, {4, 5}, {0, 5}});
  AdjList k = irreducible_kernel(g);
  CHECK(k.edge_count() == 6);
  CHECK(k.has_edge(0, 1));
  CHECK(k.has_edge(0, 2));
  CHECK(k.has_edge(1, 3));
  CHECK(k.has_edge(2, 3));
  CHECK(k.has_edge(3, 4));
  CHECK(k.has_edge(4, 5));
  CHECK(closure(k) == closure(g));
}

//----------------------------------------------------------------------
// component_ids and condensation
//----------------------------------------------------------------------

TEST_CASE("component_ids: numbers components in order")
{
  std::set<std::set<int>> components = {{0, 2}, {1}, {3, 4}};
  CHECK(component_ids(components) == std::vector<int>{0, 1, 0, 2, 2});
}

TEST_CASE("condensation: one vertex per component")
{
  // components 0 is {0,1} and 1 is {2,3}
  AdjList g = make_graph(4, {{0, 1}, {1, 0}, {1, 2}, {2, 3}, {3, 2}});
  AdjList c = condensation(g, {0, 0, 1, 1});
  CHECK(c.vertex_count() == 2);
  CHECK(c.edge_count() == 1);
  CHECK(c.has_edge(0, 1));
}

TEST_CASE("condensation: edges between same components reduce to one edge")
{
  AdjList g = make_graph(4, {{0, 1}, {1, 0}, {0, 2}, {1, 3}, {2, 3},
                             {3, 2}});
  AdjList c = condensation(g, {0, 0, 1, 1});
  CHECK(c.edge_count() == 1);
  CHECK(c.has_edge(0, 1));
}

TEST_CASE("condensation: each vertex is in its own component")
{
  AdjList g = make_graph(3, {{0, 1}, {1, 2}, {0, 2}});
  AdjList c = condensation(g, {0, 1, 2});
  CHECK(c.vertex_count() == 3);
  CHECK(c.edge_count() == 3);
}

//----------------------------------------------------------------------
// transitive_reduction
//----------------------------------------------------------------------

TEST_CASE("transitive_reduction: one vertex")
{
  AdjList r = transitive_reduction(AdjList(1));
  CHECK(r.vertex_count() == 1);
  CHECK(r.edge_count() == 0);
}

TEST_CASE("transitive_reduction: one vertex with a self-loop")
{
  AdjList r = transitive_reduction(make_graph(1, {{0, 0}}));
  CHECK(r.vertex_count() == 1);
  CHECK(r.edge_count() == 0);
}

TEST_CASE("transitive_reduction: removes a transitive edge")
{
  AdjList r = transitive_reduction(make_graph(3, {{0, 1}, {1, 2}, {0, 2}}));
  CHECK(r.vertex_count() == 3);
  CHECK(r.edge_count() == 2);
  CHECK(r.has_edge(0, 1));
  CHECK(r.has_edge(1, 2));
}

TEST_CASE("transitive_reduction: one component")
{
  AdjList r = transitive_reduction(make_graph(2, {{0, 1}, {1, 0}}));
  CHECK(r.edge_count() == 2);
  CHECK(r.has_edge(0, 1));
  CHECK(r.has_edge(1, 0));
}

TEST_CASE("transitive_reduction: two components")
{
  AdjList g = make_graph(4, {{0, 1}, {1, 0}, {1, 2}, {2, 3}, {3, 2}});
  AdjList r = transitive_reduction(g);
  CHECK(r.vertex_count() == 4);
  CHECK(r.edge_count() == 5);
  CHECK(closure(r) == closure(g));
}

TEST_CASE("transitive_reduction: a component with extra edges")
{
  AdjList g = make_graph(4, {{0, 1}, {1, 0}, {1, 2}, {2, 1}, {0, 3},
                             {3, 0}, {1, 3}, {3, 1}});
  AdjList r = transitive_reduction(g);
  CHECK(r.edge_count() == 4);
  CHECK(closure(r) == closure(g));
}

TEST_CASE("transitive_reduction: example from class")
{
  AdjList g = make_graph(12, {{0, 1}, {1, 2}, {1, 3}, {1, 4}, {2, 5},
                              {4, 1}, {4, 5}, {4, 6}, {5, 2}, {5, 7},
                              {6, 7}, {6, 9}, {7, 10}, {8, 6}, {9, 8},
                              {10, 11}, {11, 9}});
  AdjList r = transitive_reduction(g);
  CHECK(r.vertex_count() == 12);
  CHECK(r.edge_count() == 14);
  CHECK(closure(r) == closure(g));
}

TEST_CASE("transitive_reduction: eight vertices and four components")
{
  AdjList g = make_graph(8, {{0, 1}, {0, 4}, {1, 3}, {1, 5}, {2, 0},
                             {2, 3}, {2, 7}, {3, 1}, {4, 0}, {4, 5},
                             {6, 2}, {7, 3}, {7, 6}});
  AdjList r = transitive_reduction(g);
  CHECK(r.vertex_count() == 8);
  CHECK(r.edge_count() == 10);
  CHECK(closure(r) == closure(g));
}

//----------------------------------------------------------------------
// euler_path
//----------------------------------------------------------------------

TEST_CASE("euler_path: graph with no edges")
{
  CHECK(euler_path(AdjList(1)).empty());
}

TEST_CASE("euler_path: one edge")
{
  CHECK(euler_path(make_graph(2, {{0, 1}})) == std::vector<int>{0, 1});
}

TEST_CASE("euler_path: a self-loop")
{
  CHECK(euler_path(make_graph(1, {{0, 0}})) == std::vector<int>{0, 0});
}

TEST_CASE("euler_path: two-vertex cycle")
{
  AdjList g = make_graph(2, {{0, 1}, {1, 0}});
  CHECK(is_euler_path(g, euler_path(g)));
}

TEST_CASE("euler_path: a simple path")
{
  CHECK(euler_path(make_graph(3, {{0, 1}, {1, 2}})) ==
        std::vector<int>{0, 1, 2});
}

TEST_CASE("euler_path: starts at the source")
{
  AdjList g = make_graph(3, {{0, 1}, {1, 0}, {1, 2}});
  CHECK(euler_path(g) == std::vector<int>{1, 0, 1, 2});
}

TEST_CASE("euler_path: three vertices with more than one path")
{
  AdjList g = make_graph(3, {{0, 1}, {1, 0}, {1, 2}, {2, 1}, {2, 0}});
  std::vector<int> path = euler_path(g);
  CHECK(is_euler_path(g, path));
  REQUIRE(!path.empty());
  CHECK(path.front() == 2);
  CHECK(path.back() == 0);
}

TEST_CASE("euler_path: example from class")
{
  AdjList g = make_graph(5, {{0, 2}, {1, 0}, {1, 3}, {2, 1}, {2, 3},
                             {3, 1}, {3, 4}});
  std::vector<int> path = euler_path(g);
  CHECK(is_euler_path(g, path));
  REQUIRE(!path.empty());
  CHECK(path.front() == 2);
  CHECK(path.back() == 4);
}

TEST_CASE("euler_path: an Euler cycle")
{
  AdjList g = make_graph(4, {{0, 1}, {1, 2}, {2, 0}, {2, 3}, {3, 2}});
  CHECK(is_euler_path(g, euler_path(g)));
}

TEST_CASE("euler_path: a vertex with two more out-edges than in-edges")
{
  CHECK(euler_path(make_graph(3, {{0, 2}, {1, 0}, {1, 2}})).empty());
}

TEST_CASE("euler_path: two sources and two sinks")
{
  CHECK(euler_path(make_graph(4, {{0, 1}, {0, 3}, {1, 2}, {2, 1},
                                  {2, 3}, {3, 0}})).empty());
}

//----------------------------------------------------------------------
// residual_network
//----------------------------------------------------------------------

TEST_CASE("residual_network: no flow gives only forward edges")
{
  Network network = make_network(2, {{0, 1, 10}});
  Network r = residual_network(network, {{{0, 1}, 0}});
  CHECK(r.graph.edge_count() == 1);
  CHECK(r.graph.has_edge(0, 1));
  CHECK(r.capacity == EdgeMap{{{0, 1}, 10}});
}

TEST_CASE("residual_network: some flow gives forward and backward edges")
{
  Network network = make_network(2, {{0, 1, 10}});
  Network r = residual_network(network, {{{0, 1}, 3}});
  CHECK(r.graph.edge_count() == 2);
  CHECK(r.graph.has_edge(0, 1));
  CHECK(r.graph.has_edge(1, 0));
  CHECK(r.capacity == EdgeMap{{{0, 1}, 7}, {{1, 0}, 3}});
}

TEST_CASE("residual_network: a full edge gives only a backward edge")
{
  Network network = make_network(3, {{0, 1, 10}, {1, 2, 5}});
  Network r = residual_network(network, {{{0, 1}, 5}, {{1, 2}, 5}});
  CHECK(r.graph.edge_count() == 3);
  CHECK(r.graph.has_edge(2, 1));
  CHECK_FALSE(r.graph.has_edge(1, 2));
  CHECK(r.capacity == EdgeMap{{{0, 1}, 5}, {{1, 0}, 5}, {{2, 1}, 5}});
}

TEST_CASE("residual_network: keeps every vertex")
{
  Network network = make_network(3, {{0, 1, 10}});
  Network r = residual_network(network, {{{0, 1}, 3}});
  CHECK(r.graph.vertex_count() == 3);
}

//----------------------------------------------------------------------
// shortest_path
//----------------------------------------------------------------------

TEST_CASE("shortest_path: from a vertex to itself")
{
  CHECK(shortest_path(AdjList(2), 1, 1) == std::vector<int>{1});
}

TEST_CASE("shortest_path: one edge")
{
  AdjList g = make_graph(2, {{0, 1}});
  CHECK(shortest_path(g, 0, 1) == std::vector<int>{0, 1});
  CHECK(shortest_path(g, 1, 0).empty());
}

TEST_CASE("shortest_path: picks the path with fewer edges")
{
  AdjList g = make_graph(5, {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {0, 4}});
  CHECK(shortest_path(g, 0, 4) == std::vector<int>{0, 4});
  CHECK(shortest_path(g, 1, 4) == std::vector<int>{1, 2, 3, 4});
}

TEST_CASE("shortest_path: picks the shortest of three paths")
{
  // paths 0->1->2->5, 0->3->5, and 0->4->6->7->5
  AdjList g = make_graph(8, {{0, 1}, {1, 2}, {2, 5}, {0, 3}, {3, 5},
                             {0, 4}, {4, 6}, {6, 7}, {7, 5}});
  CHECK(shortest_path(g, 0, 5) == std::vector<int>{0, 3, 5});
}

//----------------------------------------------------------------------
// max_flow and flow_value
//----------------------------------------------------------------------

TEST_CASE("flow_value: total flow out of the source")
{
  Network network = make_network(3, {{0, 1, 5}, {0, 2, 5}, {1, 2, 5}});
  EdgeMap flow = {{{0, 1}, 3}, {{0, 2}, 4}, {{1, 2}, 3}};
  CHECK(flow_value(network.graph, flow, 0) == 7);
}

TEST_CASE("flow_value: a source other than 0")
{
  Network network = make_network(4, {{3, 1, 5}, {1, 0, 3}});
  EdgeMap flow = {{{3, 1}, 2}, {{1, 0}, 2}};
  CHECK(flow_value(network.graph, flow, 3) == 2);
}

TEST_CASE("max_flow: one edge")
{
  Network network = make_network(2, {{0, 1, 10}});
  EdgeMap flow = max_flow(network, 0, 1);
  CHECK(flow == EdgeMap{{{0, 1}, 10}});
}

TEST_CASE("max_flow: one path")
{
  Network network = make_network(4, {{0, 1, 20}, {1, 2, 10}, {2, 3, 30}});
  EdgeMap flow = max_flow(network, 0, 3);
  CHECK(flow == EdgeMap{{{0, 1}, 10}, {{1, 2}, 10}, {{2, 3}, 10}});
}

TEST_CASE("max_flow: two paths")
{
  Network network = make_network(4, {{0, 1, 10}, {0, 2, 12}, {1, 3, 12},
                                     {2, 3, 10}});
  EdgeMap flow = max_flow(network, 0, 3);
  CHECK(flow == EdgeMap{{{0, 1}, 10}, {{0, 2}, 10}, {{1, 3}, 10},
                        {{2, 3}, 10}});
}

TEST_CASE("max_flow: three paths")
{
  Network network = make_network(4, {{0, 1, 8}, {0, 2, 14}, {1, 3, 12},
                                     {2, 1, 2}, {2, 3, 10}});
  EdgeMap flow = max_flow(network, 0, 3);
  CHECK(flow == EdgeMap{{{0, 1}, 8}, {{0, 2}, 12}, {{1, 3}, 10},
                        {{2, 1}, 2}, {{2, 3}, 10}});
}

TEST_CASE("max_flow: example from class")
{
  Network network = make_network(6, {{0, 1, 16}, {0, 2, 13}, {1, 3, 12},
                                     {2, 1, 4}, {2, 4, 14}, {3, 2, 9},
                                     {3, 5, 20}, {4, 3, 7}, {4, 5, 4}});
  EdgeMap flow = max_flow(network, 0, 5);
  CHECK(is_valid_flow(network, flow, 0, 5));
  CHECK(flow_value(network.graph, flow, 0) == 23);
}

TEST_CASE("max_flow: needs a backward edge in the residual network")
{
  Network network = make_network(6, {{0, 1, 1}, {1, 2, 1}, {2, 3, 1},
                                     {0, 4, 1}, {4, 2, 1}, {1, 5, 1},
                                     {5, 3, 1}});
  EdgeMap flow = max_flow(network, 0, 3);
  CHECK(is_valid_flow(network, flow, 0, 3));
  CHECK(flow_value(network.graph, flow, 0) == 2);
}

TEST_CASE("max_flow: a source other than 0")
{
  Network network = make_network(4, {{3, 1, 5}, {1, 0, 3}});
  EdgeMap flow = max_flow(network, 3, 0);
  CHECK(flow == EdgeMap{{{3, 1}, 3}, {{1, 0}, 3}});
}

TEST_CASE("max_flow: no path from the source to the sink")
{
  Network network = make_network(3, {{0, 1, 5}, {2, 1, 5}});
  EdgeMap flow = max_flow(network, 0, 2);
  CHECK(flow == EdgeMap{{{0, 1}, 0}, {{2, 1}, 0}});
}
