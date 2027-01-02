#pragma once
// snippet: min_monoid
template<typename T = ll> struct Min {
  static T op(T a, T b) { return min(a, b); }
  static T e() { return inf; }
};
