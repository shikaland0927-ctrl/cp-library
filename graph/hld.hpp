#pragma once
// snippet: hld
struct HLD {
  ll n;
  vector<vector<ll>> g;
  vector<ll> par, sz, depth, head, id, out, tour;

  HLD(ll n) : n(n), g(n), par(n, -1), sz(n, 1), depth(n), head(n), id(n), out(n), tour(n) {}

  void add_edge(ll u, ll v) {
    g[u].eb(v);
    g[v].eb(u);
  }

  void build(ll root = 0) {
    dfs_sz(root, -1);
    head[root] = root;
    ll i = 0;
    dfs_hld(root, -1, i);
  }

  void dfs_sz(ll v, ll p) {
    for (ll &u : g[v]) if (u != p) {
      par[u] = v;
      depth[u] = depth[v] + 1;
      dfs_sz(u, v);
      sz[v] += sz[u];
      if (g[v][0] == p || sz[u] > sz[g[v][0]]) swap(u, g[v][0]);
    }
  }

  void dfs_hld(ll v, ll p, ll &i) {
    id[v] = i;
    tour[i] = v;
    i++;
    for (ll u : g[v]) if (u != p) {
      head[u] = (u == g[v][0] ? head[v] : u);
      dfs_hld(u, v, i);
    }
    out[v] = i;
  }

  ll lca(ll u, ll v) const {
    while (head[u] != head[v]) {
      if (id[u] > id[v]) swap(u, v);
      v = par[head[v]];
    }
    return id[u] < id[v] ? u : v;
  }

  ll dist(ll u, ll v) const { return depth[u] + depth[v] - depth[lca(u, v)] * 2; }

  ll la(ll v, ll k) const {
    if (k < 0 || k > depth[v]) return -1;
    while (depth[v] - depth[head[v]] < k) {
      k -= depth[v] - depth[head[v]] + 1;
      v = par[head[v]];
    }
    return tour[id[v] - k];
  }

  ll jump(ll u, ll v, ll k) const {
    ll l = lca(u, v);
    ll du = depth[u] - depth[l], dv = depth[v] - depth[l];
    if (k < 0 || k > du + dv) return -1;
    return k <= du ? la(u, k) : la(v, du + dv - k);
  }

  ll edge_id(ll u, ll v) const { return max(id[u], id[v]); }

  vector<pll> path(ll u, ll v, bool vertex = false) const {
    vector<pll> res;
    while (head[u] != head[v]) {
      if (id[u] > id[v]) swap(u, v);
      res.eb(id[head[v]], id[v] + 1);
      v = par[head[v]];
    }
    if (id[u] > id[v]) swap(u, v);
    res.eb(id[u] + !vertex, id[v] + 1);
    return res;
  }

  pll subtree(ll v, bool vertex = false) const { return {id[v] + !vertex, out[v]}; }
};
