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

  bool is_prime(ll x) const {
    if (x <= 1 || x > n) return false;
    return spf[x] == x;
  }

  vector<pll> prime_factors(ll x) const {
    vector<pll> res;
    if (x <= 1) return res;
    else if (x <= n) {
      while (x != 1) {
        ll p = spf[x];
        ll exp = 0;
        while (spf[x] == p) {
          x /= p;
          exp++;
        }
        res.eb(p, exp);
      }
      return res;
    } else {
      assert(x < (n + 1) * (n + 1));
      for (ll p : primes) {
        if (p * p > x) break;
        ll exp = 0;
        while (x % p == 0) {
          x /= p;
          exp++;
        }
        if (exp != 0) res.eb(p, exp);
      }
      if (x != 1) res.eb(x, 1);
      return res;
    }
  }

  ll count_divisors(ll x) const {
    if (x <= 0) return 0;
    ll res = 1;
    for (auto [p, exp] : prime_factors(x)) res *= exp + 1;
    return res;
  }

  ll sum_divisors(ll x) const {
    if (x <= 0) return 0;
    ll res = 1;
    for (auto [p, exp] : prime_factors(x)) {
      ll sum = 0;
      ll pw = 1;
      rep (i, exp + 1) {
        sum += pw;
        pw *= p;
      }
      res *= sum;
    }
    return res;
  }

  vector<ll> divisors(ll x) const {
    if (x <= 0) return {};
    auto factors = prime_factors(x);
    vector<ll> res;
    auto dfs = [&](auto dfs, ll idx, ll val) -> void {
      if (idx == ssize(factors)) {
        res.eb(val);
        return;
      }
      auto [p, exp] = factors[idx];
      ll pw = 1;
      rep (i, exp + 1) {
        dfs(dfs, idx + 1, val * pw);
        pw *= p;
      }
    };
    dfs(dfs, 0, 1);
    sort(all(res));
    return res;
  }

  ll totient(ll x) const {
    if (x <= 0) return 0;
    ll res = x;
    for (auto [p, exp] : prime_factors(x)) res = res / p * (p - 1);
    return res;
  }
};
