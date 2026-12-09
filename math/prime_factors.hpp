#pragma once
// snippet: pf
vector<pll> prime_factors(ll n) {
  vector<pll> res;
  for (ll p = 2; p * p <= n; p++) {
    if (n % p != 0) continue;
    ll exp = 0;
    while (n % p == 0) {
      exp++;
      n /= p;
    }
    res.eb(p, exp);
  }
  if (n != 1) res.eb(n, 1);
  return res;
}
