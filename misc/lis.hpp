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
/*
    -- Constructor --
    LIS<T = ll> lis(const vector<T> &v, bool strictly = true)
    Time Complexity: O(N log N)

    v: Target array
    strictly: true -> Strictly increasing, false -> Non-decreasing

    -- Members --
    vector<ll> lis.len
    len[i]: Length of the longest increasing subsequence ending at v[i]

    -- Getter Methods --
    ll lis.size()
    Size of the LIS

    vector<T> lis.get_val()
    Time Complexity: O(lis.size())
    Returns an array of the values that make up the LIS

    vector<ll> lis.get_id()
    Time Complexity: O(lis.size())
    Returns an array of the indices in the original array v of the elements that make up the LIS
*/
