#pragma once
#include "graph/graph.hpp"
#include "graph/shortest_path.hpp"
// snippet: bfs01
template<typename T> ShortestPath<T> bfs01(const Graph<T> &g, const vector<ll> &ss) {
  ShortestPath<T> res(g.n, ss);
  auto &[dist, pre] = res;
  deque<ll> dq;
  for (ll s : ss) dq.eb(s);
  while (dq.size()) {
    ll v = dq.front(); dq.pf();
    for (auto [u, cost] : g[v]) {
      assert(cost == 0 || cost == 1);
      if (chmin(dist[u], dist[v] + cost)) {
        pre[u] = v;
        if (cost == 0) dq.ef(u);
        else dq.eb(u);
      }
    }
  }
  return res;
}
template<typename T> ShortestPath<T> bfs01(const Graph<T> &g, ll s = 0) { return bfs01(g, vector<ll>{s}); }
