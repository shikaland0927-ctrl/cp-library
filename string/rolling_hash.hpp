#pragma once
// snippet: rolling_hash
struct RollingHash {
  static const ll mod = (1LL << 61) - 1;
  static inline const ll base = mt19937_64(random_device{}())() % (mod - 2) + 2;
  vector<ll> hash, power;

  RollingHash(const string &s) {
    ll n = s.size();
    hash.assign(n + 1, 0);
    power.assign(n + 1, 1);
    rep (i, n) {
      hash[i + 1] = mul(hash[i], base) + s[i];
      if (hash[i + 1] >= mod) hash[i + 1] -= mod;
      power[i + 1] = mul(power[i], base);
    }
  }

  static ll mul(ll a, ll b) {
    __int128_t c = (__int128_t)a * b;
    return add(c >> 61, c & mod);
  }

  static ll add(ll a, ll b) {
    if ((a += b) >= mod) a -= mod;
    return a;
  }

  ll get(ll l, ll r) { return add(hash[r], mod - mul(hash[l], power[r - l])); }
};
