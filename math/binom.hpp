#pragma once
// snippet: binom
template<typename T> T binom(ll n, ll k) {
  if (k < 0 || n < k) return 0;
  if (k > n - k) k = n - k;
  T res = 1;
  rep (i, k) res = res * (n - i) / (i + 1);
  return res;
}
/*
    mint binom<mint>(ll n, ll k)
    Time Complexity: O(min(k, n - k) log mod) (To be used when n is huge and a table cannot be built, but k is small)
*/
