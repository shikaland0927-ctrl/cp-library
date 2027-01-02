#pragma once
// snippet: min_plus
template<typename U = ll> struct MinPlus {
  using T = U;
  static T add(T a, T b) { return min(a, b); }
  static T mul(T a, T b) { return a == zero() || b == zero() ? zero() : a + b; }
  static T zero() { return inf; }
  static T one() { return 0; }
};
