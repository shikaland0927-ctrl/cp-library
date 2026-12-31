#pragma once
// snippet: enumerate_quotients
vector<tuple<ll, ll, ll>> enumerate_quotients(ll n) {
  vector<tuple<ll, ll, ll>> res;
  for (ll l = 1, r; l <= n; l = r) {
    ll q = n / l;
    r = n / q + 1;
    res.eb(q, l, r);
  }
  return res;
}
