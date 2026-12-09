// FILE: hw6_algos_test.cpp
// NAME: S. Bowers
// DATE: Fall, 2026
// DESC: Unit tests for the minimum spanning tree and 0-1 knapsack
//       algorithms.

#include <algorithm>
#include <set>
#include <tuple>
#include <utility>
#include <vector>
#include "doctest.h"
#include "adj_list.h"
#include "hw6_algos.h"

//----------------------------------------------------------------------
// Helper functions
//----------------------------------------------------------------------

// Returns an undirected graph with n vertices and the given edges (x,
// y, w) for w the weight of the edge between x and y.
WeightedGraph make_graph(int n, const std::vector<std::tuple<int,int,int>>& edges)
{
  WeightedGraph g{AdjList(n), {}};
  for (auto [x, y, w] : edges) {
    g.graph.add_edge(x, y);
    g.graph.add_edge(y, x);
    g.weight[{x, y}] = w;
    g.weight[{y, x}] = w;
  }
  return g;
}

// Returns an undirected graph with n vertices and the given edges.
AdjList make_adj_list(int n, const std::vector<std::pair<int,int>>& edges)
{
  AdjList g(n);
  for (auto [x, y] : edges) {
    g.add_edge(x, y);
    g.add_edge(y, x);
  }
  return g;
}

// Returns the sum of the weights in g of the given edges.
int tree_weight(const WeightedGraph& g,
                const std::set<std::pair<int,int>>& edges)
{
  int total = 0;
  for (auto [x, y] : edges)
    total += g.weight.at({x, y});
  return total;
}

// Returns true if edges holds n - 1 edges of g, each with x < y, and
// the edges connect all vertices.
bool is_spanning_tree(const WeightedGraph& g,
                      const std::set<std::pair<int,int>>& edges)
{
  int n = g.graph.vertex_count();
  if (int(edges.size()) != n - 1)
    return false;
  for (auto [x, y] : edges)
    if (x >= y or !g.graph.has_edge(x, y))
      return false;
  std::vector<int> label(n);
  for (int x = 0; x < n; ++x)
    label[x] = x;
  // check that the edges connect all vertices
  bool changed = true;
  while (changed) {
    changed = false;
    for (auto [x, y] : edges) {
      int low = std::min(label[x], label[y]);
      if (label[x] != low or label[y] != low) {
        label[x] = low;
        label[y] = low;
        changed = true;
      }
    }
  }
  for (int x = 0; x < n; ++x)
    if (label[x] != 0)
      return false;
  return true;
}

// Returns true if items are indexes into weights, the total weight is
// at most capacity, and the total value is equal to the value in the
// last entry of A.
bool is_best_knapsack(const std::vector<int>& values,
                      const std::vector<int>& weights, int capacity,
                      const Table& A, const std::set<int>& items)
{
  int total_value = 0;
  int total_weight = 0;
  for (int i : items) {
    if (i < 0 or i >= int(weights.size()))
      return false;
    total_value += values[i];
    total_weight += weights[i];
  }
  return total_weight <= capacity and total_value == A.back().back();
}

//----------------------------------------------------------------------
// Example graphs
//----------------------------------------------------------------------

// The example from class (lect-12), with a unique minimum spanning tree.
WeightedGraph class_graph()
{
  return make_graph(4, {{0,1,1}, {1,3,2}, {0,3,3}, {0,2,4}, {2,3,5}});
}

// Six vertices, with a unique minimum spanning tree (weight 33).
WeightedGraph six_graph()
{
  return make_graph(6, {{0,1,7}, {0,2,9}, {0,5,14}, {1,2,10}, {1,3,15},
                        {2,3,11}, {2,5,2}, {3,4,6}, {4,5,9}});
}

// Eight vertices, with a unique minimum spanning tree (weight 102).
WeightedGraph eight_graph()
{
  return make_graph(8, {{0,1,7}, {1,2,32}, {2,3,56}, {3,4,54}, {4,5,41},
                        {5,6,10}, {6,7,26}, {0,7,4}, {2,7,8}, {1,5,38},
                        {0,5,58}, {1,3,52}, {1,4,45}, {1,6,2}, {2,5,16},
                        {3,7,30}});
}

//----------------------------------------------------------------------
// sorted_edges
//----------------------------------------------------------------------

TEST_CASE("sorted_edges: no edges")
{
  WeightedGraph g = make_graph(3, {});
  CHECK(sorted_edges(g).empty());
}

TEST_CASE("sorted_edges: one edge is listed once with x < y")
{
  WeightedGraph g = make_graph(4, {{3,1,5}});
  std::vector<std::tuple<int,int,int>> expected = {{5,1,3}};
  CHECK(sorted_edges(g) == expected);
}

TEST_CASE("sorted_edges: class example")
{
  std::vector<std::tuple<int,int,int>> expected =
    {{1,0,1}, {2,1,3}, {3,0,3}, {4,0,2}, {5,2,3}};
  CHECK(sorted_edges(class_graph()) == expected);
}

TEST_CASE("sorted_edges: ties by x, then y")
{
  WeightedGraph g = make_graph(4, {{2,3,1}, {0,3,1}, {1,2,0}, {0,1,1}});
  std::vector<std::tuple<int,int,int>> expected =
    {{0,1,2}, {1,0,1}, {1,0,3}, {1,2,3}};
  CHECK(sorted_edges(g) == expected);
}

TEST_CASE("sorted_edges: negative weights")
{
  WeightedGraph g = make_graph(3, {{0,1,4}, {1,2,-3}, {0,2,0}});
  std::vector<std::tuple<int,int,int>> expected =
    {{-3,1,2}, {0,0,2}, {4,0,1}};
  CHECK(sorted_edges(g) == expected);
}

//----------------------------------------------------------------------
// connected
//----------------------------------------------------------------------

TEST_CASE("connected: one edge")
{
  AdjList g = make_adj_list(2, {{0,1}});
  CHECK(connected(g, 0, 1));
  CHECK(connected(g, 1, 0));
}

TEST_CASE("connected: no edges")
{
  AdjList g = make_adj_list(3, {});
  CHECK_FALSE(connected(g, 0, 1));
  CHECK_FALSE(connected(g, 2, 0));
}

TEST_CASE("connected: a path of several edges")
{
  AdjList g = make_adj_list(5, {{0,1}, {1,2}, {2,3}, {3,4}});
  CHECK(connected(g, 0, 4));
  CHECK(connected(g, 4, 0));
  CHECK(connected(g, 1, 3));
}

TEST_CASE("connected: two components")
{
  AdjList g = make_adj_list(6, {{0,1}, {1,2}, {3,4}, {4,5}});
  CHECK(connected(g, 0, 2));
  CHECK(connected(g, 3, 5));
  CHECK_FALSE(connected(g, 0, 3));
  CHECK_FALSE(connected(g, 5, 2));
}

TEST_CASE("connected: a cycle")
{
  AdjList g = make_adj_list(5, {{0,1}, {1,2}, {2,0}, {3,4}});
  CHECK(connected(g, 0, 2));
  CHECK(connected(g, 2, 1));
  CHECK_FALSE(connected(g, 1, 4));
}

TEST_CASE("connected: ignores edge directions")
{
  AdjList g(4);
  g.add_edge(0, 2);
  g.add_edge(1, 2);
  CHECK(connected(g, 0, 1));
  CHECK(connected(g, 1, 0));
  CHECK(connected(g, 2, 0));
  CHECK_FALSE(connected(g, 0, 3));
}

//----------------------------------------------------------------------
// prim_mst
//----------------------------------------------------------------------

TEST_CASE("prim_mst: one vertex")
{
  WeightedGraph g = make_graph(1, {});
  std::set<std::pair<int,int>> t = prim_mst(g);
  CHECK(t.empty());
}

TEST_CASE("prim_mst: one edge")
{
  WeightedGraph g = make_graph(2, {{0,1,3}});
  std::set<std::pair<int,int>> t = prim_mst(g);
  CHECK(is_spanning_tree(g, t));
  CHECK(tree_weight(g, t) == 3);
}

TEST_CASE("prim_mst: class example")
{
  WeightedGraph g = class_graph();
  std::set<std::pair<int,int>> t = prim_mst(g);
  CHECK(is_spanning_tree(g, t));
  std::set<std::pair<int,int>> expected = {{0,1}, {0,2}, {1,3}};
  CHECK(t == expected);
  CHECK(tree_weight(g, t) == 7);
}

TEST_CASE("prim_mst: the cheapest edges are not at vertex 0")
{
  WeightedGraph g = make_graph(4, {{0,1,5}, {1,2,1}, {2,3,1}, {0,3,6}});
  std::set<std::pair<int,int>> t = prim_mst(g);
  CHECK(is_spanning_tree(g, t));
  std::set<std::pair<int,int>> expected = {{0,1}, {1,2}, {2,3}};
  CHECK(t == expected);
}

TEST_CASE("prim_mst: negative weights")
{
  WeightedGraph g = make_graph(3, {{0,1,-2}, {1,2,3}, {0,2,-1}});
  std::set<std::pair<int,int>> t = prim_mst(g);
  CHECK(is_spanning_tree(g, t));
  CHECK(tree_weight(g, t) == -3);
}

TEST_CASE("prim_mst: equal weights")
{
  WeightedGraph g = make_graph(4, {{0,1,1}, {1,2,1}, {2,3,1}, {3,0,1},
                                   {0,2,1}});
  std::set<std::pair<int,int>> t = prim_mst(g);
  CHECK(is_spanning_tree(g, t));
  CHECK(tree_weight(g, t) == 3);
}

TEST_CASE("prim_mst: six vertices")
{
  WeightedGraph g = six_graph();
  std::set<std::pair<int,int>> t = prim_mst(g);
  CHECK(is_spanning_tree(g, t));
  std::set<std::pair<int,int>> expected =
    {{0,1}, {0,2}, {2,5}, {3,4}, {4,5}};
  CHECK(t == expected);
  CHECK(tree_weight(g, t) == 33);
}

TEST_CASE("prim_mst: eight vertices")
{
  WeightedGraph g = eight_graph();
  std::set<std::pair<int,int>> t = prim_mst(g);
  CHECK(is_spanning_tree(g, t));
  std::set<std::pair<int,int>> expected =
    {{0,1}, {0,7}, {1,6}, {2,7}, {3,7}, {4,5}, {5,6}};
  CHECK(t == expected);
  CHECK(tree_weight(g, t) == 102);
}

//----------------------------------------------------------------------
// kruskal_mst
//----------------------------------------------------------------------

TEST_CASE("kruskal_mst: one vertex")
{
  WeightedGraph g = make_graph(1, {});
  std::set<std::pair<int,int>> t = kruskal_mst(g);
  CHECK(t.empty());
}

TEST_CASE("kruskal_mst: one edge")
{
  WeightedGraph g = make_graph(2, {{0,1,3}});
  std::set<std::pair<int,int>> t = kruskal_mst(g);
  CHECK(is_spanning_tree(g, t));
  CHECK(tree_weight(g, t) == 3);
}

TEST_CASE("kruskal_mst: class example")
{
  WeightedGraph g = class_graph();
  std::set<std::pair<int,int>> t = kruskal_mst(g);
  CHECK(is_spanning_tree(g, t));
  std::set<std::pair<int,int>> expected = {{0,1}, {0,2}, {1,3}};
  CHECK(t == expected);
  CHECK(tree_weight(g, t) == 7);
}

TEST_CASE("kruskal_mst: skips an edge that makes a cycle")
{
  WeightedGraph g = make_graph(4, {{0,1,1}, {1,2,2}, {0,2,3}, {2,3,4}});
  std::set<std::pair<int,int>> t = kruskal_mst(g);
  CHECK(is_spanning_tree(g, t));
  std::set<std::pair<int,int>> expected = {{0,1}, {1,2}, {2,3}};
  CHECK(t == expected);
}

TEST_CASE("kruskal_mst: a cycle of equal weights")
{
  WeightedGraph g = make_graph(4, {{0,1,1}, {1,2,1}, {0,2,1}, {2,3,5}});
  std::set<std::pair<int,int>> t = kruskal_mst(g);
  CHECK(is_spanning_tree(g, t));
  CHECK(tree_weight(g, t) == 7);
}

TEST_CASE("kruskal_mst: negative weights")
{
  WeightedGraph g = make_graph(3, {{0,1,-2}, {1,2,3}, {0,2,-1}});
  std::set<std::pair<int,int>> t = kruskal_mst(g);
  CHECK(is_spanning_tree(g, t));
  CHECK(tree_weight(g, t) == -3);
}

TEST_CASE("kruskal_mst: equal weights")
{
  WeightedGraph g = make_graph(4, {{0,1,1}, {1,2,1}, {2,3,1}, {3,0,1},
                                   {0,2,1}});
  std::set<std::pair<int,int>> t = kruskal_mst(g);
  CHECK(is_spanning_tree(g, t));
  CHECK(tree_weight(g, t) == 3);
}

TEST_CASE("kruskal_mst: six vertices")
{
  WeightedGraph g = six_graph();
  std::set<std::pair<int,int>> t = kruskal_mst(g);
  CHECK(is_spanning_tree(g, t));
  std::set<std::pair<int,int>> expected =
    {{0,1}, {0,2}, {2,5}, {3,4}, {4,5}};
  CHECK(t == expected);
  CHECK(tree_weight(g, t) == 33);
}

TEST_CASE("kruskal_mst: eight vertices")
{
  WeightedGraph g = eight_graph();
  std::set<std::pair<int,int>> t = kruskal_mst(g);
  CHECK(is_spanning_tree(g, t));
  std::set<std::pair<int,int>> expected =
    {{0,1}, {0,7}, {1,6}, {2,7}, {3,7}, {4,5}, {5,6}};
  CHECK(t == expected);
  CHECK(tree_weight(g, t) == 102);
}

//----------------------------------------------------------------------
// knapsack
//----------------------------------------------------------------------

TEST_CASE("knapsack: no items")
{
  Table expected = {{0, 0, 0, 0}};
  CHECK(knapsack({}, {}, 3) == expected);
}

TEST_CASE("knapsack: capacity 0")
{
  Table expected = {{0}, {0}};
  CHECK(knapsack({5}, {1}, 0) == expected);
}

TEST_CASE("knapsack: three items")
{
  Table expected = {{0, 0, 0, 0, 0},
                    {0, 3, 3, 3, 3},
                    {0, 3, 4, 7, 7},
                    {0, 3, 4, 7, 8}};
  CHECK(knapsack({3, 4, 5}, {1, 2, 3}, 4) == expected);
}

TEST_CASE("knapsack: an item heavier than the capacity")
{
  Table expected = {{0, 0, 0, 0, 0},
                    {0, 0, 0, 0, 0},
                    {0, 1, 1, 1, 1}};
  CHECK(knapsack({10, 1}, {5, 1}, 4) == expected);
}

TEST_CASE("knapsack: five items")
{
  Table A = knapsack({1, 2, 3, 4, 5}, {1, 3, 2, 5, 4}, 9);
  REQUIRE(A.size() == 6);
  REQUIRE(A[5].size() == 10);
  CHECK(A[5][9] == 10);
}

TEST_CASE("knapsack: six items")
{
  Table A = knapsack({1, 2, 3, 4, 6, 5}, {2, 1, 3, 3, 4, 2}, 8);
  REQUIRE(A.size() == 7);
  REQUIRE(A[6].size() == 9);
  CHECK(A[6][8] == 13);
}

//----------------------------------------------------------------------
// knapsack_items
//----------------------------------------------------------------------

TEST_CASE("knapsack_items: no items")
{
  Table A = {{0, 0, 0, 0}};
  CHECK(knapsack_items(A, {}).empty());
}

TEST_CASE("knapsack_items: capacity 0")
{
  std::vector<int> values = {5, 3};
  std::vector<int> weights = {1, 2};
  Table A = knapsack(values, weights, 0);
  CHECK(knapsack_items(A, weights).empty());
}

TEST_CASE("knapsack_items: no items fit")
{
  std::vector<int> values = {4, 5};
  std::vector<int> weights = {3, 4};
  Table A = knapsack(values, weights, 2);
  CHECK(knapsack_items(A, weights).empty());
}

TEST_CASE("knapsack_items: three items")
{
  Table A = {{0, 0, 0, 0, 0},
             {0, 3, 3, 3, 3},
             {0, 3, 4, 7, 7},
             {0, 3, 4, 7, 8}};
  std::set<int> expected = {0, 2};
  CHECK(knapsack_items(A, {1, 2, 3}) == expected);
}

TEST_CASE("knapsack_items: an item heavier than the capacity")
{
  std::vector<int> values = {10, 1};
  std::vector<int> weights = {5, 1};
  Table A = knapsack(values, weights, 4);
  std::set<int> expected = {1};
  CHECK(knapsack_items(A, weights) == expected);
}

TEST_CASE("knapsack_items: skips the item with the highest value per weight")
{
  std::vector<int> values = {60, 100, 120};
  std::vector<int> weights = {10, 20, 30};
  Table A = knapsack(values, weights, 50);
  std::set<int> expected = {1, 2};
  CHECK(knapsack_items(A, weights) == expected);
}

TEST_CASE("knapsack_items: five items")
{
  std::vector<int> values = {1, 2, 3, 4, 5};
  std::vector<int> weights = {1, 3, 2, 5, 4};
  Table A = knapsack(values, weights, 9);
  std::set<int> expected = {1, 2, 4};
  CHECK(knapsack_items(A, weights) == expected);
}

TEST_CASE("knapsack_items: six items")
{
  std::vector<int> values = {1, 2, 3, 4, 6, 5};
  std::vector<int> weights = {2, 1, 3, 3, 4, 2};
  Table A = knapsack(values, weights, 8);
  std::set<int> expected = {1, 4, 5};
  CHECK(knapsack_items(A, weights) == expected);
}

TEST_CASE("knapsack_items: equal items")
{
  std::vector<int> values = {1, 1, 1};
  std::vector<int> weights = {1, 1, 1};
  Table A = knapsack(values, weights, 2);
  REQUIRE(A.size() == 4);
  std::set<int> items = knapsack_items(A, weights);
  CHECK(items.size() == 2);
  CHECK(is_best_knapsack(values, weights, 2, A, items));
}

TEST_CASE("knapsack_items: two optimal item sets")
{
  std::vector<int> values = {5, 2, 3};
  std::vector<int> weights = {4, 2, 2};
  Table A = knapsack(values, weights, 4);
  REQUIRE(A.size() == 4);
  std::set<int> items = knapsack_items(A, weights);
  std::set<int> first = {0};
  std::set<int> second = {1, 2};
  CHECK((items == first or items == second));
}
