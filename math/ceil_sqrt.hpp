#pragma once
#include "math/floor_sqrt.hpp"
// snippet: ceil_sqrt
ll ceil_sqrt(ll x) {
  if (x == 0) return 0;
  return floor_sqrt(x - 1) + 1;
}
