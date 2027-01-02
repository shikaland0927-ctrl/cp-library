#pragma once
// snippet: persistent_segtree
template<typename M> struct PersistentSegtree {
  using S = decltype(M::e());

private:
  struct Node {
    ll lc, rc;
    S val;
  };

  ll n;
  vector<Node> nodes;
  vector<ll> roots;

  ll build(ll l, ll r) {
    ll u = nodes.size();
    nodes.eb(-1, -1, M::e());
    if (r - l <= 1) return u;
    ll m = l + (r - l) / 2;
    ll lc = build(l, m);
    ll rc = build(m, r);
    nodes[u].lc = lc;
    nodes[u].rc = rc;
    return u;
  }
  
  ll build(const vector<S> &v, ll l, ll r) {
    ll u = nodes.size();
    nodes.eb(-1, -1, M::e());
    if (r - l <= 1) {
      if (r > l) nodes[u].val = v[l]; 
      return u;
    }
    ll m = l + (r - l) / 2;
    ll lc = build(v, l, m);
    ll rc = build(v, m, r);
    nodes[u].lc = lc;
    nodes[u].rc = rc;
    nodes[u].val = M::op(nodes[lc].val, nodes[rc].val);
    return u;
  }

  ll set_rec(ll u, ll l, ll r, ll p, S x) {
    ll v = nodes.size();
    nodes.eb(nodes[u]);
    if (r - l == 1) {
      nodes[v].val = x;
      return v;
    }
    ll m = l + (r - l) / 2;
    if (p < m) nodes[v].lc = set_rec(nodes[u].lc, l, m, p, x);
    else nodes[v].rc = set_rec(nodes[u].rc, m, r, p, x);
    nodes[v].val = M::op(nodes[nodes[v].lc].val, nodes[nodes[v].rc].val);
    return v;
  }

  S get_rec(ll u, ll l, ll r, ll p) const {
    if (r - l == 1) return nodes[u].val;
    ll m = l + (r - l) / 2;
    if (p < m) return get_rec(nodes[u].lc, l, m, p);
    return get_rec(nodes[u].rc, m, r, p);
  }

  S prod_rec(ll u, ll l, ll r, ll ql, ll qr) const {
    if (qr <= l || r <= ql) return M::e();
    if (ql <= l && r <= qr) return nodes[u].val;
    ll m = l + (r - l) / 2;
    return M::op(prod_rec(nodes[u].lc, l, m, ql, qr), prod_rec(nodes[u].rc, m, r, ql, qr));
  }

public:
  PersistentSegtree() : n(0) {}
  explicit PersistentSegtree(ll n) : n(n) { roots.eb(build(0, n)); }
  explicit PersistentSegtree(const vector<S> &v) : n(v.size()) { roots.eb(build(v, 0, n)); }

  ll set(ll version, ll p, S x) {
    assert(0 <= p && p < n);
    assert(0 <= version && version < ssize(roots));
    ll new_root = set_rec(roots[version], 0, n, p, x);
    roots.eb(new_root);
    return roots.size() - 1;
  }

  S get(ll version, ll p) const {
    assert(0 <= p && p < n);
    assert(0 <= version && version < ssize(roots));
    return get_rec(roots[version], 0, n, p);
  }

  S prod(ll version, ll l, ll r) const {
    assert(0 <= l && l <= r && r <= n);
    assert(0 <= version && version < ssize(roots));
    return prod_rec(roots[version], 0, n, l, r);
  }

  S all_prod(ll version) const {
    assert(0 <= version && version < ssize(roots));
    return nodes[roots[version]].val;
  }

  ll version_count() const { return roots.size(); }
};
