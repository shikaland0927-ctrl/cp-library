#pragma once
// snippet: ceil
template<typename T, typename U> auto ceil(T x, U y) {
  assert(y != 0);
  return x / y + ((x ^ y) >= 0 && x % y != 0);
}
