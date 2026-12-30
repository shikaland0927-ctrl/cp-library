#pragma once
// snippet: tree_diameter
template<typename T = ll> struct TreeDiameter {
  vector<vector<pair<ll, T>>> g;
  ll n, ep1, ep2;
  T dia;
  vector<ll> parent;

  TreeDiameter(ll n) : g(n), n(n), parent(n) {}

  void add_edge(ll u, ll v, T cost = 1) {
    g[u].eb(v, cost);
    g[v].eb(u, cost);
  }

  void build() {
    auto [_, u] = bfs(0);
    auto [d, v] = bfs(u);
    dia = d;
    ep1 = u;
    ep2 = v;
  }

  pair<T, ll> bfs(ll s) {
    parent.assign(n, -1);
    vector<T> dist(n, 0);
    queue<ll> q;
    q.em(s);
    pair<T, ll> res = {0, s};
    while (q.size()) {
      ll v = q.front(); q.pop();
      if (dist[v] > res.fi) res = {dist[v], v};
      for (auto [u, cost] : g[v]) if (u != parent[v]) {
        dist[u] = dist[v] + cost;
        parent[u] = v;
        q.em(u);
      }
    }
    return res;
  }

  vector<ll> get_path() {
    vector<ll> path;
    for (ll v = ep2; v != -1; v = parent[v]) path.eb(v);
    reverse(all(path));
    return path;
  }

  vector<ll> get_center() {
    vector<ll> path = get_path();
    ll m = path.size();
    if (m & 1) return {path[m / 2]};
    return {path[m / 2 - 1], path[m / 2]};
  }

  vector<T> get_distance(ll s) {
    vector<T> dist(n, -1);
    queue<ll> q;
    q.em(s);
    dist[s] = 0;
    while (q.size()) {
      ll v = q.front(); q.pop();
      for (auto [u, cost] : g[v]) if (dist[u] == -1) {
        dist[u] = dist[v] + cost;
        q.em(u);
      }
    }
    return dist;
  }

  vector<pair<T, ll>> get_farthest() {
    vector<T> dist1 = get_distance(ep1);
    vector<T> dist2 = get_distance(ep2);
    vector<pair<T, ll>> res(n);
    rep (v, n) {
      if (dist1[v] > dist2[v]) res[v] = {dist1[v], ep1};
      else res[v] = {dist2[v], ep2};
    }
    return res;
  }
};
