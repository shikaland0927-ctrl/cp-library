#pragma once
// snippet: lis
template<typename T = ll> struct LIS {
  vector<T> v;
  vector<ll> dp, pre, len;

  LIS(const vector<T> &v, bool strictly = true) : v(v), pre(v.size(), -1), len(v.size()) {
    vector<T> tail;
    rep (i, ssize(v)) {
      auto it = (strictly ? lb(all(tail), v[i]) : ub(all(tail), v[i]));
      ll pos = it - tail.begin();
      if (it == tail.end()) {
        tail.eb(v[i]);
        dp.eb(i);
      } else {
        tail[pos] = v[i];
        dp[pos] = i;
      }
      if (pos > 0) pre[i] = dp[pos - 1];
      len[i] = pos + 1;
    }
  }

  ll size() const { return dp.size(); }

  vector<ll> id() const {
    vector<ll> res;
    for (ll now = dp.empty() ? -1 : dp.back(); now != -1; now = pre[now]) res.eb(now);
    reverse(all(res));
    return res;
  }

  vector<T> val() const {
    vector<T> res;
    for (ll i : id()) res.eb(v[i]);
    return res;
  }
};
