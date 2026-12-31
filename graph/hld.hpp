#pragma once
#include "graph/graph.hpp"
// snippet: hld
struct HLD {
  ll n;
  vector<ll> par, sz, depth, heavy, head, id, out, tour;

  template<typename T> HLD(const Graph<T> &g, ll root = 0)
      : n(g.n), par(n, -1), sz(n, 1), depth(n), heavy(n, -1), head(n), id(n), out(n) {
    dfs_sz(g, root);
    assert(sz[root] == n);
    dfs_hld(g, root, root);
  }

  template<typename T> void dfs_sz(const Graph<T> &g, ll v) {
    for (ll u : g[v]) if (u != par[v]) {
      par[u] = v;
      depth[u] = depth[v] + 1;
      dfs_sz(g, u);
      sz[v] += sz[u];
      if (heavy[v] == -1 || sz[u] > sz[heavy[v]]) heavy[v] = u;
    }
  }

  template<typename T> void dfs_hld(const Graph<T> &g, ll v, ll h) {
    head[v] = h;
    id[v] = tour.size();
    tour.eb(v);
    if (heavy[v] != -1) dfs_hld(g, heavy[v], h);
    for (ll u : g[v]) if (u != par[v] && u != heavy[v]) dfs_hld(g, u, u);
    out[v] = tour.size();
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

  vector<tuple<ll, ll, bool>> ordered_path(ll u, ll v, bool vertex = false) const {
    vector<tuple<ll, ll, bool>> up, down;
    while (head[u] != head[v]) {
      if (id[u] > id[v]) {
        up.eb(id[head[u]], id[u] + 1, true);
        u = par[head[u]];
      } else {
        down.eb(id[head[v]], id[v] + 1, false);
        v = par[head[v]];
      }
    }
    if (id[u] > id[v]) up.eb(id[v] + !vertex, id[u] + 1, true);
    else down.eb(id[u] + !vertex, id[v] + 1, false);
    up.insert(up.end(), down.rbegin(), down.rend());
    return up;
  }

  pll subtree(ll v, bool vertex = false) const { return {id[v] + !vertex, out[v]}; }
};
