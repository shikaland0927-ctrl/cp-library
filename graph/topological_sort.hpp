#pragma once
#include "graph/graph.hpp"
// snippet: topological_sort
template<typename T> vector<ll> topological_sort(const Graph<T> &g) {
  vector<ll> indegree(g.n);
  rep (v, g.n) for (ll u : g[v]) indegree[u]++;

  queue<ll> q;
  // lexicographically smallest
  // priority_queue<ll, vector<ll>, greater<>> q;
  rep (v, g.n) if (indegree[v] == 0) q.em(v);

  vector<ll> order;
  while (q.size()) {
    ll v = q.front(); q.pop();
    order.eb(v);
    for (ll u : g[v]) if (--indegree[u] == 0) q.em(u);
  }
  if (ssize(order) != g.n) return {};
  return order;
}
