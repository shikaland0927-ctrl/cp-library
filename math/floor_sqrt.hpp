#pragma once
// snippet: floor_sqrt
ll floor_sqrt(ll x) {
  assert(x >= 0);
  ll res = sqrtl(x);
  while ((__int128_t)res * res > x) res--;
  while ((__int128_t)(res + 1) * (res + 1) <= x) res++;
  return res;
}
