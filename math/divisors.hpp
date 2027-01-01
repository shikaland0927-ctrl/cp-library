#pragma once
// snippet: divisors
vector<ll> divisors(ll n) {
  vector<ll> res;
  for (ll d = 1; d * d <= n; d++) {
    if (n % d == 0) {
      res.eb(d);
      if (d * d != n) res.eb(n / d);
    }
  }
  sort(all(res));
  return res;
}

vector<ll> divisors(const vector<pll> &factors) {
  vector<ll> res = {1};
  for (auto [p, exp] : factors) {
    ll m = res.size() * exp;
    rep (i, m) res.eb(res[i] * p);
  }
  sort(all(res));
  return res;
}
