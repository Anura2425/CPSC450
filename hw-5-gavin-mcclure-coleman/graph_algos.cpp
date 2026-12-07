// FILE: graph_algos.cpp
// NAME: Gavin McClure-Coleman
// DATE: Fall, 2026
// DESC: Function definitions for the transitive reduction, Euler path,
//       and max flow functions.

#include <algorithm>
#include <cstdlib>
#include <queue>
#include <stack>
#include "graph_algos.h"

//----------------------------------------------------------------------
// Transitive reduction
//----------------------------------------------------------------------

bool reachable(const AdjList& g, int x, int y)
{
  if (!g.has_vertex(x) || !g.has_vertex(y)){
    return false;
  }
  if(x == y){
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
    for(int next : g.out(curr)){
      if (next == y){
        return true;
      }
      if (!visited[next]){
        visited[next] = true;
        q.push(next);
      }
    }
  }
  return false;
}

AdjList irreducible_kernel(const AdjList& g)
{
  int n = g.vertex_count();
  AdjList kernel(n);

  // collect edges sorted by (x,y)
  std::vector<std::pair<int,int>> edges;
  for (int x = 0; x < n; ++x){
    for (int y : g.out(x)){
      if (x != y) { // make sure not self loop
        edges.push_back({x, y});
      }
    }
  }
  std::sort(edges.begin(), edges.end());

  for (const auto& e : edges){
    kernel.add_edge(e.first, e.second);
  }

  for (const auto& e : edges){
    int x = e.first;
    int y = e.second;
    if (!kernel.has_edge(x,y)){
      continue;
    }

    kernel.remove_edge(x, y);
    if(!reachable(kernel, x, y)){
      kernel.add_edge(x, y);
    }
  }

  return kernel;
}

std::vector<int> component_ids(const std::set<std::set<int>>& components)
{
  int max_v = -1;
  for (const auto& component : components){
    for (int v : component){
      if (v > max_v) {
        max_v = v;
      }
    }
  }

  if (max_v < 0){
    return {};
  }

  std::vector<int> ids(max_v + 1, -1);
  int comp_id = 0;
  for (const auto& component :components){
    for (int v : component) {
      ids[v] = comp_id;
    }
    ++comp_id;
  }
  return ids;
}

AdjList condensation(const AdjList& g, const std::vector<int>& ids)
{
  int components = 0;
  for (int id : ids) {
    if (id + 1 > components){
      components = id + 1;
    }
  }
  if (components < 1){
    components = 1;
  }

  AdjList dag(components);
  int n = g.vertex_count();
  for (int u = 0; u < n; ++u){
    int cu = ids[u];
    for (int v : g.out(u)){
      int cv = ids[v];
      if (cu != cv && !dag.has_edge(cu, cv)){
        dag.add_edge(cu, cv);
      }
    }
  }
  return dag;
}

AdjList transitive_reduction(const AdjList& g)
{
  int n = g.vertex_count();
  AdjList reduced(n);

  // compute SCCs and condensation graph
  std::set<std::set<int>> sccs = strongly_connected_components(g);
  std::vector<int> ids = component_ids(sccs);
  AdjList dag = condensation(g, ids);

  // compute irreducible kernel of condensation graph
  AdjList dag_kernel = irreducible_kernel(dag);

  // replace each SCC with nontrivial graph with a simple directed cycle like we went over in class
  for (const auto& component : sccs){
    if (component.size() > 1){
      std::vector<int> vertices(component.begin(), component.end());
      std::sort(vertices.begin(), vertices.end());
      for (size_t i = 0; i < vertices.size(); ++i){
        int u = vertices[i];
        int v = vertices[(i + 1) % vertices.size()];
        if (u != v) {
          reduced.add_edge(u, v);
        }
      }
    }
  }

  // keep a bridge from g for each edge in the reduced condensation graph
  int components = dag_kernel.vertex_count();
  for (int cu = 0; cu < components; ++cu){
    for (int cv : dag_kernel.out(cu)){
      if (cu == cv) {
        continue;
      }
      bool added_flag = false;
      for (int u = 0; u < n && !added_flag; ++u){
        if (ids[u] != cu){
          continue;
        }
        for (int v : g.out(u)){
          if (ids[v] == cv){
            if (u != v){
              reduced.add_edge(u,v);
            }
            added_flag = true;
            break;
          }
        }
      }
    }
  }

  return reduced;
}

//----------------------------------------------------------------------
// Euler paths
//----------------------------------------------------------------------

std::vector<int> euler_path(const AdjList& g)
{
  int n = g.vertex_count();
  std::vector<int> in_deg(n, 0);
  std::vector<int> out_deg(n, 0);
  std::vector<std::vector<int>> adj(n);
  int edge_total = 0;

  for (int u = 0; u < n; ++u){
    for (int v : g.out(u)){
      adj[u].push_back(v);
      ++out_deg[u];
      ++in_deg[v];
      ++edge_total;
    }
  }
  

  if (edge_total == 0){
    return {};
  }

  int sources = 0;
  int sinks = 0;
  int start = -1;
  int fallback = -1;
  for (int v = 0; v < n; ++v){
    if (out_deg[v] > 0 && fallback == -1){
      fallback = v;
    }
    int diff = out_deg[v] - in_deg[v];
    if (diff == 1){
      ++sources;
      start = v;
    } else if (diff == -1){
      ++sinks;
    } else if (diff != 0){
      return {};
    }
  }
  if (!((sources == 1 &&sinks == 1) || (sources == 0 && sinks == 0))){
    return {};
  }
  if (start == -1){
    start = fallback;
  }

  std::vector<size_t> next_idx(n, 0);
  std::stack<int> stk;
  std::vector<int> rev_path;
  stk.push(start);

  while (!stk.empty()){
    int u = stk.top();
    if (next_idx[u] < adj[u].size()){
      int v = adj[u][next_idx[u]];
      ++next_idx[u];
      stk.push(v);
    }else{
      rev_path.push_back(u);
      stk.pop();
    }
  }

  if (static_cast<int>(rev_path.size()) != edge_total + 1){
    return {};
  }

  std::reverse(rev_path.begin(), rev_path.end());
  return rev_path;
}

//----------------------------------------------------------------------
// Max flow
//----------------------------------------------------------------------

Network residual_network(const Network& network, const EdgeMap& flow)
{
  int n = network.graph.vertex_count();
  AdjList res_graph(n);
  EdgeMap res_cap;

  for (int u = 0; u < n; ++u){
    for (int v : network.graph.out(u)){
      int cap = 0;
      auto cap_it = network.capacity.find({u, v});
      if (cap_it != network.capacity.end()){
        cap = cap_it->second;
      }

      int f = 0;
      auto flow_it = flow.find({u, v});
      if (flow_it != flow.end()){
        f = flow_it->second;
      }

      int rem_forward = cap - f;
      if (rem_forward > 0){
        res_graph.add_edge(u,v);
        res_cap[{u, v}] += rem_forward;
      }

      if (f > 0){
        res_graph.add_edge(v, u);
        res_cap[{v, u}] += f;
      }
    }
  }
  return Network{res_graph, res_cap};
}

std::vector<int> shortest_path(const AdjList& g, int s, int t)
{
  if (!g.has_vertex(s) || !g.has_vertex(t)){
    return{};
  }
  if (s == t){
    return {s};
  }

  int n = g.vertex_count();
  std::vector<int> parent(n, -1);
  std::vector<bool> visited(n, false);
  std::queue<int> q;

  visited[s] = true;
  q.push(s);

  while (!q.empty()){
    int curr = q.front();
    q.pop();
    for (int nxt : g.out(curr)) {
      if (!visited[nxt]){
        visited[nxt] = true;
        parent[nxt] = curr;
        if (nxt == t) {
          std::vector<int> path;
          for (int v = t; v != -1; v = parent[v]){
            path.push_back(v);
          }
          std::reverse(path.begin(), path.end());
          return path;
        }
        q.push(nxt);
      }
    }
  }
  return {};
}

EdgeMap max_flow(const Network& network, int s, int t)
{
  EdgeMap flow;
  int n = network.graph.vertex_count();
  for (int u = 0; u < n; ++u){
    for (int v : network.graph.out(u)) {
      flow[{u, v}] = 0;
    }
  }

  while (true){
    Network res = residual_network(network, flow);
    std::vector<int> path = shortest_path(res.graph, s, t);
    if (path.empty()){
      break;
    }

    int bottleneck = -1;
    for (size_t i = 0; i + 1 < path.size(); ++i){
      int u = path[i];
      int v = path[i + 1];
      int cap = res.capacity[{u, v}];
      if (bottleneck == -1 || cap < bottleneck) {
        bottleneck = cap;
      }
    }

    for (size_t i = 0; i + 1 < path.size(); ++i){
      int u = path[i];
      int v = path[i+1];
      if (network.graph.has_edge(u, v)){
        flow[{u, v}] += bottleneck;
      } else {
        flow[{v, u}] -= bottleneck;
      }
    }
  }
  return flow;
}

int flow_value(const AdjList& g, const EdgeMap& flow, int s)
{
  if (!g.has_vertex(s)) {
    return 0;
  }
  int total = 0;
  for (int v : g.out(s)){
    auto it = flow.find({s, v});
    if (it != flow.end()) {
      total += it->second;
    }
  }

  return total;
}
