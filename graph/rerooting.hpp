#pragma once
#include "graph/graph.hpp"
// snippet: rerooting
template<typename E,
         typename V,
         E (*merge)(E, E),
         E (*e)(),
         auto put_edge,
         V (*put_vertex)(E, ll),
         typename T>
vector<V> rerooting(const Graph<T> &g) {
  ll n = g.n;
  ll up = 0;
  vector<ll> par(n, -1), order = {0};
  rep (i, n) {
    assert(i < ssize(order));
    ll v = order[i];
    for (ll u : g[v]) {
      if (u == par[v]) {
        up++;
      } else {
        par[u] = v;
        order.eb(u);
      }
    }
  }
  assert(ssize(order) == n && up == n - 1);

  vector<V> dp(n), rest(n);  // rest[v]: the value of par[v] without the subtree of v
  vector<E> down(n, e());
  rrep (i, n) {
    ll v = order[i];
    E x = e();
    for (const auto &edge : g[v]) if (edge.to != par[v]) {
      down[edge.to] = put_edge(dp[edge.to], edge);
      x = merge(x, down[edge.to]);
    }
    dp[v] = put_vertex(x, v);
  }

  for (ll v : order) {
    ll m = g[v].size();
    vector<E> val, suf(m + 1, e());
    for (const auto &edge : g[v]) val.eb(edge.to == par[v] ? put_edge(rest[v], edge) : down[edge.to]);
    rrep (i, m) suf[i] = merge(val[i], suf[i + 1]);
    dp[v] = put_vertex(suf[0], v);
    E pref = e();
    rep (i, m) {
      ll u = g[v][i];
      if (u != par[v]) rest[u] = put_vertex(merge(pref, suf[i + 1]), v);
      pref = merge(pref, val[i]);
    }
  }
  return dp;
}
