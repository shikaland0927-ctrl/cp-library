#pragma once
// snippet: ceil_sqrt
ll ceil_sqrt(ll x) {
  assert(x >= 0);
  ll res = sqrtl(x);
  while ((__int128_t)res * res < x) res++;
  while (res > 0 && (__int128_t)(res - 1) * (res - 1) >= x) res--;
  return res;
}
