#pragma once
// snippet: max_monoid
template<typename T = ll> struct Max {
  static T op(T a, T b) { return max(a, b); }
  static T e() { return -inf; }
};
