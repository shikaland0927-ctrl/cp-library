#pragma once
// snippet: rolling_hash
struct RollingHash {
  static const ll mod = (1LL << 61) - 1;
  vector<ll> hash, power;
  ll base;

  RollingHash(const string &s, ll base = 0) : base(base) {
    ll n = s.size();
    if (this->base == 0) {
      random_device rd;
      mt19937_64 rng(rd());
      this->base = rng() % (mod - 2) + 2;
    }
    hash.assign(n + 1, 0);
    power.assign(n + 1, 1);
    rep (i, n) {
      hash[i + 1] = mul(hash[i], this->base) + s[i];
      if (hash[i + 1] >= mod) hash[i + 1] -= mod;
      power[i + 1] = mul(power[i], this->base);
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
