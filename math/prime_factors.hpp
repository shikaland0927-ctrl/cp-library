#pragma once
// snippet: prime_factors
vector<pll> prime_factors(ll n) {
  vector<pll> res;
  for (ll p = 2; p * p <= n; p++) {
    ll exp = 0;
    for (; n % p == 0; n /= p) exp++;
    if (exp) res.eb(p, exp);
  }
  if (n != 1) res.eb(n, 1);
  return res;
}
