#pragma once
// snippet: interval_map
template<typename T = ll, typename V = ll> struct IntervalMap {
  struct Node {
    T l;
    mutable T r;
    mutable V val;
    Node(T l, T r, V val) : l(l), r(r), val(val) {}
    bool operator<(const Node &node) const { return l < node.l; }
  };

  const V null;
  set<Node> st;

  IntervalMap(V null = -1) : null(null) {}
  IntervalMap(const vector<V> &v, V null = -1) : null(null) {
    for (ll l = 0, r = 0; l < ssize(v); l = r) {
      while (r < ssize(v) && v[r] == v[l]) r++;
      if (v[l] != null) st.emplace_hint(st.end(), l, r, v[l]);
    }
  }

  auto get(T x) const {
    auto it = st.ub(Node(x, x, null));
    if (it == st.begin()) return st.end();
    it--;
    return x < it->r ? it : st.end();
  }

  V get_val(T x) const {
    auto it = get(x);
    return it == st.end() ? null : it->val;
  }

  T mex(T x = 0) const {
    auto it = get(x);
    if (it == st.end()) return x;
    T r = it->r;
    while (++it != st.end() && it->l == r) r = it->r;
    return r;
  }

  template<typename F> void each(T l, T r, F f) const {
    if (l >= r) return;
    auto it = st.ub(Node(l, l, null));
    if (it != st.begin() && l < prev(it)->r) it--;
    for (; it != st.end() && it->l < r; it++) f(max(l, it->l), min(r, it->r), it->val);
  }

  auto split(T x) {
    auto it = st.lb(Node(x, x, null));
    if (it == st.begin()) return it;
    auto p = prev(it);
    if (p->r <= x) return it;
    T r = exchange(p->r, x);
    return st.emplace_hint(it, x, r, p->val);
  }

  void erase(T l, T r) {
    if (l >= r) return;
    auto it = split(r);
    st.erase(split(l), it);
  }

  void update(T l, T r, V v) {
    if (l >= r) return;
    auto it = split(r);
    it = st.erase(split(l), it);
    if (v == null) return;
    if (it != st.end() && it->l == r && it->val == v) {
      r = it->r;
      it = st.erase(it);
    }
    if (it != st.begin() && prev(it)->r == l && prev(it)->val == v) prev(it)->r = r;
    else st.emplace_hint(it, l, r, v);
  }
};
