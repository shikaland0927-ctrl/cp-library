#pragma once
// snippet: mo
struct Mo {
  ll n, block_size;
  vector<ll> L, R, ord;

  Mo(ll n) : n(n) {}

  void add_query(ll l, ll r) {
    L.eb(l);
    R.eb(r);
  }

  void build() {
    ll q = L.size();
    block_size = max(1LL, ll(n / sqrt(max(1LL, q))));
    ord.resize(q);
    iota(all(ord), 0);
    sort(all(ord), [&](ll i, ll j) {
      ll b_i = L[i] / block_size;
      ll b_j = L[j] / block_size;
      if (b_i != b_j) return b_i < b_j;
      return (b_i & 1) ? R[i] > R[j] : R[i] < R[j];
    });
  }

  template<typename Add, typename Del, typename Rem>
  void run(Add add, Del del, Rem rem) {
    if (ord.size() != L.size()) build();
    ll l = 0, r = 0;
    for (ll i : ord) {
      while (l > L[i]) add(--l);
      while (r < R[i]) add(r++);
      while (l < L[i]) del(l++);
      while (r > R[i]) del(--r);
      rem(i);
    }
  }
};
