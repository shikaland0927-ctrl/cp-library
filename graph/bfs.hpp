#pragma once
#include "graph/graph.hpp"
#include "graph/shortest_path.hpp"
// snippet: bfs
template<typename T> ShortestPath<T> bfs(const Graph<T> &g, const vector<ll> &ss) {
  ShortestPath<T> res(g.n, ss);
  auto &[dist, pre] = res;
  queue<ll> q;
  for (ll s : ss) q.em(s);
  while (q.size()) {
    ll v = q.front(); q.pop();
    for (auto [u, cost] : g[v]) {
      assert(cost == 1);
      if (chmin(dist[u], dist[v] + cost)) {
        pre[u] = v;
        q.em(u);
      }
    }
  }
  return res;
}
template<typename T> ShortestPath<T> bfs(const Graph<T> &g, ll s = 0) { return bfs(g, vector<ll>{s}); }
