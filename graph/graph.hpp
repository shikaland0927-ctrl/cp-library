#pragma once
// snippet: graph
struct Graph {
  ll n;
  vector<vector<pair<ll, ll>>> g;
  vector<ll> dist, pre;

  Graph(ll n) : n(n), g(n), dist(n, inf), pre(n, -1) {}

  void add_edge(ll u, ll v, ll cost = 1) { g[u].eb(v, cost); }

  vector<ll> bfs(ll s = 0) {
    dist[s] = 0;
    queue<ll> q;
    q.em(s);
    while (q.size()) {
      ll v = q.front(); q.pop();
      for (const auto &[u, cost] : g[v]) {
        assert(cost == 1);
        if (chmin(dist[u], dist[v] + cost)) {
          pre[u] = v;
          q.em(u);
        }
      }
    }
    return dist;
  }

  vector<ll> bfs01(ll s = 0) {
    dist[s] = 0;
    deque<ll> dq;
    dq.eb(s);
    while (dq.size()) {
      ll v = dq.front(); dq.pf();
      for (const auto &[u, cost] : g[v]) {
        assert(cost == 0 || cost == 1);
        if (chmin(dist[u], dist[v] + cost)) {
          pre[u] = v;
          if (cost == 0) dq.ef(u);
          else dq.eb(u);
        }
      }
    }
    return dist;
  }

  vector<ll> dijkstra(ll s = 0) {
    dist[s] = 0;
    priority_queue<pair<ll, ll>, vector<pair<ll, ll>>, greater<>> pq;
    pq.em(0, s);
    while (pq.size()) {
      auto [d, v] = pq.top(); pq.pop();
      if (dist[v] < d) continue;
      for (const auto &[u, cost] : g[v]) {
        assert(cost >= 0);
        if (chmin(dist[u], d + cost)) {
          pre[u] = v;
          pq.em(dist[u], u);
        }
      }
    }
    return dist;
  }

  vector<ll> bellman_ford(ll s = 0) {
    dist[s] = 0;
    rep (n - 1) {
      bool update = false;
      rep (v, n) {
        if (dist[v] == inf) continue;
        for (const auto &[u, cost] : g[v]) if (chmin(dist[u], dist[v] + cost)) {
          pre[u] = v;
          update = true;
        }
      }
      if (!update) break;
    }
    rep (n) rep (v, n) {
      if (dist[v] == inf) continue;
      for (const auto &[u, cost] : g[v])
        if (dist[v] == -inf || dist[u] > dist[v] + cost) dist[u] = -inf;
    }
    return dist;
  }

  vector<ll> topological_sort() const {
    vector<ll> indegree(n);
    rep (v, n) for (const auto &[u, cost] : g[v]) indegree[u]++;

    queue<ll> q;
    // lexicographically smallest
    // priority_queue<ll, vector<ll>, greater<>> q;
    rep (v, n) if (indegree[v] == 0) q.em(v);

    vector<ll> order;
    while (q.size()) {
      ll v = q.front(); q.pop();
      order.eb(v);
      for (const auto &[u, cost] : g[v]) {
        if (--indegree[u] == 0) q.em(u);
      }
    }
    if (ssize(order) != n) return {};
    return order;
  }

  vector<ll> get_path(ll t) {
    if (dist[t] == inf) return {};
    vector<ll> path;
    for (ll v = t; v != -1; v = pre[v]) path.eb(v);
    reverse(all(path));
    return path;
  }
};
/*
    -- Add Edge --
    void graph.add_edge(ll u, ll v, ll cost = 1)
    Adds a directed edge u -> v.
*/
