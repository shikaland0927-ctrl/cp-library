#pragma once
// snippet: to_base
string to_base(ll n, ll base) {
  assert(n >= 0 && 2 <= base && base <= 36);
  if (n == 0) return "0";
  string res;
  while (n > 0) {
    res += "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"[n % base];
    n /= base;
  }
  reverse(all(res));
  return res;
}
