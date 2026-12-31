#pragma once
#include "graph/graph.hpp"
#include "graph/shortest_path.hpp"
// snippet: dijkstra
template<typename T> ShortestPath<T> dijkstra(const Graph<T> &g, const vector<ll> &ss) {
  ShortestPath<T> res(g.n, ss);
  auto &[dist, pre] = res;
  priority_queue<pair<T, ll>, vector<pair<T, ll>>, greater<>> pq;
  for (ll s : ss) pq.em(0, s);
  while (pq.size()) {
    auto [d, v] = pq.top(); pq.pop();
    if (dist[v] < d) continue;
    for (auto [u, cost] : g[v]) {
      assert(cost >= 0);
      if (chmin(dist[u], d + cost)) {
        pre[u] = v;
        pq.em(dist[u], u);
      }
    }
  }
  return res;
}
template<typename T> ShortestPath<T> dijkstra(const Graph<T> &g, ll s = 0) { return dijkstra(g, vector<ll>{s}); }
