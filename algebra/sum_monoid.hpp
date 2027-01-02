#pragma once
// snippet: sum_monoid
template<typename T = ll> struct Sum {
  static T op(T a, T b) { return a + b; }
  static T e() { return {}; }
};
