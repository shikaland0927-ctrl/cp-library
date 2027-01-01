#pragma once
#include "math/matrix.hpp"
// snippet: affine
template<typename T = ll> struct Affine {
  using M = Matrix<T, 3>;

  static M I() { return M::I(); }
  static M shift(T p, T q) { return {{1, 0, p}, {0, 1, q}, {0, 0, 1}}; }
  static M scale(T p, T q) { return {{p, 0, 0}, {0, q, 0}, {0, 0, 1}}; }

  static M rot90(ll k = 1) {
    M res = I(), rot = {{0, -1, 0}, {1, 0, 0}, {0, 0, 1}};
    rep (i, k & 3) res *= rot;
    return res;
  }

  static M flip_x(T p) { return {{-1, 0, p * 2}, {0, 1, 0}, {0, 0, 1}}; }
  static M flip_y(T p) { return {{1, 0, 0}, {0, -1, p * 2}, {0, 0, 1}}; }
  static M flip_diag(T k = 0) { return {{0, 1, -k}, {1, 0, k}, {0, 0, 1}}; }
  static M flip_anti(T k = 0) { return {{0, -1, k}, {-1, 0, k}, {0, 0, 1}}; }

  static M about(const M &A, T p, T q) { return shift(p, q) * A * shift(-p, -q); }

  static pair<T, T> apply(const M &A, T x, T y) {
    return {A[0][0] * x + A[0][1] * y + A[0][2], A[1][0] * x + A[1][1] * y + A[1][2]};
  }
};
