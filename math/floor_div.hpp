#pragma once
// snippet: floor
template<typename T, typename U> auto floor(T x, U y) {
  assert(y != 0);
  return x / y - ((x ^ y) < 0 && x % y != 0);
}
