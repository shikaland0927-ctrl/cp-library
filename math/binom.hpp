#pragma once
// snippet: binom
template<typename T> T binom(ll n, ll k) {
  if (k < 0 || n < k) return 0;
  if (k > n - k) k = n - k;
  T res = 1;
  rep (i, k) res = res * (n - i) / (i + 1);
  return res;
}
