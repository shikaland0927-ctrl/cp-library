#pragma once
// snippet: sieve
struct Sieve {
  ll n;
  vector<ll> spf;
  vector<ll> primes;

  Sieve(ll n = 1) : n(n), spf(n + 1, 0) {
    rep (i, 2, n + 1) {
      if (spf[i]) continue;
      spf[i] = i;
      primes.eb(i);
      rep (j, i * i, n + 1, i) if (!spf[j]) spf[j] = i;
    }
  }

  bool is_prime(ll x) const { return 2 <= x && x <= n && spf[x] == x; }
};
