#pragma once
// snippet: lis
template<typename T = ll> struct LIS {
  vector<T> v;
  vector<ll> id, pre, len;

  LIS(const vector<T> &v, bool strictly = true) : v(v), pre(v.size(), -1), len(v.size()) {
    vector<T> dp;
    rep (i, ssize(v)) {
      auto it = (strictly ? lb(all(dp), v[i]) : ub(all(dp), v[i]));
      ll pos = it - dp.begin();
      if (it == dp.end()) {
        dp.eb(v[i]);
        id.eb(i);
      } else {
        dp[pos] = v[i];
        id[pos] = i;
      }
      if (pos > 0) pre[i] = id[pos - 1];
      len[i] = pos + 1;
    }
  }

  ll size() const { return id.size(); }

  vector<ll> get_id() const {
    vector<ll> res;
    for (ll now = id.empty() ? -1 : id.back(); now != -1; now = pre[now]) res.eb(now);
    reverse(all(res));
    return res;
  }

  vector<T> get_val() const {
    vector<T> res;
    for (ll i : get_id()) res.eb(v[i]);
    return res;
  }
};
