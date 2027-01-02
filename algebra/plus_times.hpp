#pragma once
// snippet: plus_times
template<typename U> struct PlusTimes {
  using T = U;
  static T add(T a, T b) { return a + b; }
  static T mul(T a, T b) { return a * b; }
  static T zero() { return 0; }
  static T one() { return 1; }
};
