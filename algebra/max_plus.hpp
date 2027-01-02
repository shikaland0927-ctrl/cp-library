#pragma once
// snippet: max_plus
template<typename U = ll> struct MaxPlus {
  using T = U;
  static T add(T a, T b) { return max(a, b); }
  static T mul(T a, T b) { return a == zero() || b == zero() ? zero() : a + b; }
  static T zero() { return -inf; }
  static T one() { return 0; }
};
