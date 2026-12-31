#pragma once
// snippet: graph
template<typename T = ll> struct Edge {
  ll to;
  T cost;
  operator ll() const { return to; }
};

template<typename T = ll> struct Graph {
  ll n;
  vector<vector<Edge<T>>> g;

  Graph(ll n) : n(n), g(n) {}

  void add_edge(ll u, ll v, T cost = 1) { g[u].eb(v, cost); }
  const vector<Edge<T>> &operator[](ll v) const { return g[v]; }
};
