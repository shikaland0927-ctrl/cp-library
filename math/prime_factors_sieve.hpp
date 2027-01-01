#pragma once
#include "math/sieve.hpp"
// snippet: prime_factors_sieve
vector<pll> prime_factors(const Sieve &sieve, ll x) {
  assert(1 <= x && x <= sieve.n);
  vector<pll> res;
  while (x != 1) {
    ll p = sieve.spf[x], exp = 0;
    for (; x % p == 0; x /= p) exp++;
    res.eb(p, exp);
  }
  return res;
}
