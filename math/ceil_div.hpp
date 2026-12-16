#pragma once
// snippet: ceil
template<typename T = ll> T ceil(T x, T y) {
  assert(y != 0);
  return x / y + ((x ^ y) >= 0 && x % y != 0);
}
