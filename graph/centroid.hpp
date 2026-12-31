#pragma once
#include "graph/graph.hpp"
// snippet: centroid
template<typename T> vector<ll> centroid(const Graph<T> &g) {
  vector<ll> sz(g.n, 1), res;
  auto dfs = [&](this auto &dfs, ll v, ll p) -> void {
    ll mx = 0;
    for (ll u : g[v]) if (u != p) {
      dfs(u, v);
      sz[v] += sz[u];
      chmax(mx, sz[u]);
    }
    if (max(mx, g.n - sz[v]) * 2 <= g.n) res.eb(v);
  };
  dfs(0, -1);
  assert(sz[0] == g.n);
  return res;
}
