#pragma once
#include "algebra/sum_monoid.hpp"
// snippet: doubling
template<typename S = ll, S (*op)(S, S) = sum_op<S>, S (*e)() = sum_e<S>> struct Doubling {
  static_assert(op == sum_op<S> || e != sum_e<S>, "pass e together with op");
  ll n, log_size, max_k;
  vector<vector<ll>> nxt;
  vector<vector<S>> dat;

  Doubling(const vector<ll> &to, const vector<S> &cost, ll max_k)
      : n(to.size()), max_k(max_k) {
    assert(n > 0);
    assert(ssize(cost) == n);
    assert(max_k >= 0);
    rep (j, n) assert(0 <= to[j] && to[j] < n);
    log_size = 1;
    for (ll x = max_k; x > 1; x >>= 1) log_size++;
    nxt.assign(log_size, vector<ll>(n));
    dat.assign(log_size, vector<S>(n, e()));
    nxt[0] = to;
    dat[0] = cost;
    rep (i, log_size - 1) rep (j, n) {
      ll m = nxt[i][j];
      nxt[i + 1][j] = nxt[i][m];
      dat[i + 1][j] = op(dat[i][j], dat[i][m]);
    }
  }

  pair<ll, S> jump(ll j, ll k) const {
    assert(0 <= j && j < n);
    assert(0 <= k && k <= max_k);
    S res = e();
    rep (i, log_size) if ((k >> i) & 1) {
      res = op(res, dat[i][j]);
      j = nxt[i][j];
    }
    return {j, res};
  }
};
