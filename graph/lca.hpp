#pragma once
#include "graph/graph.hpp"
#include "algebra/sum_monoid.hpp"
// snippet: lca
template<typename S = ll, S (*op)(S, S) = sum_op<S>, S (*e)() = sum_e<S>> struct LCA {
  static_assert(op == sum_op<S> || e != sum_e<S>, "pass e together with op");
  ll n, log_size;
  bool vertex = false;
  vector<vector<ll>> parent;
  vector<vector<S>> dat;
  vector<ll> depth;

  template<typename T> LCA(const Graph<T> &g, ll root = 0) : LCA(g.n) {
    dfs(g, root, -1);
    rep (v, n) for (auto [u, cost] : g[v]) if (u != parent[0][v]) dat[0][u] = cost;
    build();
  }

  template<typename T> LCA(const Graph<T> &g, const vector<S> &val, ll root = 0) : LCA(g.n) {
    vertex = true;
    dat[0] = val;
    dfs(g, root, -1);
    build();
  }

  template<typename T> void dfs(const Graph<T> &g, ll v, ll p) {
    parent[0][v] = p;
    for (ll u : g[v]) if (u != p) {
      depth[u] = depth[v] + 1;
      dfs(g, u, v);
    }
  }

  void build() {
    assert(count(all(parent[0]), -1) == 1);
    rep (i, log_size - 1) rep (v, n) {
      if (parent[i][v] < 0) {
        parent[i + 1][v] = -1;
        dat[i + 1][v] = dat[i][v];
      } else {
        parent[i + 1][v] = parent[i][parent[i][v]];
        dat[i + 1][v] = op(dat[i][v], dat[i][parent[i][v]]);
      }
    }
  }

  ll lca(ll u, ll v) {
    if (depth[u] < depth[v]) swap(u, v);
    ll diff = depth[u] - depth[v];
    rep (i, log_size) if ((diff >> i) & 1) u = parent[i][u];
    if (u == v) return u;
    rrep (i, log_size) if (parent[i][u] != parent[i][v]) {
      u = parent[i][u];
      v = parent[i][v];
    }
    return parent[0][u];
  }

  S prod_up(ll v, ll k) {
    S res = e();
    rep (i, log_size) {
      if ((k >> i) & 1) {
        if (v < 0) break;
        res = op(res, dat[i][v]);
        v = parent[i][v];
      }
    }
    return res;
  }

  S prod(ll u, ll v) {
    ll l = lca(u, v);
    S res = op(prod_up(u, depth[u] - depth[l]), prod_up(v, depth[v] - depth[l]));
    return vertex ? op(res, dat[0][l]) : res;
  }

private:
  LCA(ll n) : n(n), depth(n) {
    log_size = 1;
    while ((1LL << log_size) <= n) log_size++;
    parent.assign(log_size, vector<ll>(n, -1));
    dat.assign(log_size, vector<S>(n, e()));
  }
};
