#pragma once
// snippet: shortest_path
template<typename T> struct ShortestPath {
  vector<T> dist;
  vector<ll> pre;

  ShortestPath(ll n, const vector<ll> &ss) : dist(n, inf), pre(n, -1) {
    for (ll s : ss) dist[s] = 0;
  }

  vector<ll> path(ll t) const {
    if (dist[t] == inf || dist[t] == -inf) return {};
    vector<ll> res;
    for (ll v = t; v != -1; v = pre[v]) res.eb(v);
    reverse(all(res));
    return res;
  }
};
