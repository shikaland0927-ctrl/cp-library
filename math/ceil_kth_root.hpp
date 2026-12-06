#pragma once
#include "math/floor_kth_root.hpp"
// snippet: ceil_kth_root
ull ceil_kth_root(ull n, ull k) {
  if (n == 0) return 0;
  return floor_kth_root(n - 1, k) + 1;
}
