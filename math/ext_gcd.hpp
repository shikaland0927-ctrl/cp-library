#pragma once
// snippet: ext_gcd
tuple<ll, ll, ll> ext_gcd(ll a, ll b) {
  if (b == 0) return {a, 1, 0};
  auto [g, x, y] = ext_gcd(b, a % b);
  return {g, y, x - a / b * y};
}
