#pragma once
// snippet: bicoef
template<typename T> struct BiCoef {
  vector<T> fac, finv;
  BiCoef(ll n) : fac(n + 1), finv(n + 1) {
    fac[0] = 1;
    rep (i, n) fac[i + 1] = fac[i] * (i + 1);
    finv[n] = fac[n].inv();
    rrep (i, n) finv[i] = finv[i + 1] * (i + 1);
  }

  T C(ll n, ll k) {
    if (n < k || n < 0 || k < 0) return 0;
    return fac[n] * finv[k] * finv[n - k];
  }

  T P(ll n, ll k) {
    if (n < k || n < 0 || k < 0) return 0;
    return fac[n] * finv[n - k];
  }

  T H(ll n, ll k) {
    if (n == 0 && k == 0) return 1;
    if (n <= 0 || k < 0) return 0;
    return C(n + k - 1, k);
  }
};
/*
    -- Constructor --
    BiCoef<mint> bc(ll n)
    Time Complexity: O(n + log mod) (To be used when n is small enough to build a table, suitable for queries)

    -- Factorials and their inverses --
    vector<mint> bc.fac
    vector<mint> bc.finv

    -- Combinatorics (Number of ways) --
    mint bc.C(ll n, ll k)
    mint bc.P(ll n, ll k)
    mint bc.H(ll n, ll k)
*/
