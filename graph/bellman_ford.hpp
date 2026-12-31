#pragma once
#include "graph/graph.hpp"
#include "graph/shortest_path.hpp"
// snippet: bellman_ford
template<typename T> ShortestPath<T> bellman_ford(const Graph<T> &g, const vector<ll> &ss) {
  ShortestPath<T> res(g.n, ss);
  auto &[dist, pre] = res;
  rep (g.n - 1) {
    bool update = false;
    rep (v, g.n) {
      if (dist[v] == inf) continue;
      for (auto [u, cost] : g[v]) if (chmin(dist[u], dist[v] + cost)) {
        pre[u] = v;
        update = true;
      }
    }
    if (!update) break;
  }
  rep (g.n) rep (v, g.n) {
    if (dist[v] == inf) continue;
    for (auto [u, cost] : g[v])
      if (dist[v] == -inf || dist[u] > dist[v] + cost) dist[u] = -inf;
  }
  return res;
}
template<typename T> ShortestPath<T> bellman_ford(const Graph<T> &g, ll s = 0) { return bellman_ford(g, vector<ll>{s}); }
