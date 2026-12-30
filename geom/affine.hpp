#pragma once
#include "math/matrix.hpp"
// snippet: affine
template<typename T = ll> struct Affine {
  using M = Matrix<T>;

  static M I() { return M::I(3); }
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
/*
    -- Overview --
    using Af = Affine<T = ll>;
    Each function except apply returns a 3 x 3 Matrix<T> that acts on the column vector (x, y, 1)
    * Note: The later operation goes on the left (cur = op * cur)

    -- Identity / Translation / Scaling --
    Matrix<T> Af::I()
    (x, y) -> (x, y)

    Matrix<T> Af::shift(T p, T q)
    (x, y) -> (x + p, y + q)

    Matrix<T> Af::scale(T p, T q)
    (x, y) -> (p * x, q * y)

    -- Rotation --
    Matrix<T> Af::rot90(ll k = 1)
    Rotates by 90 * k degrees counter-clockwise around the origin (k can be negative)
    k = 1 : (x, y) -> (-y, x)

    -- Reflection --
    Matrix<T> Af::flip_x(T p)
    Reflects across the line x = p : (x, y) -> (2p - x, y)

    Matrix<T> Af::flip_y(T p)
    Reflects across the line y = p : (x, y) -> (x, 2p - y)

    Matrix<T> Af::flip_diag(T k = 0)
    Reflects across the line y = x + k : (x, y) -> (y - k, x + k)

    Matrix<T> Af::flip_anti(T k = 0)
    Reflects across the line y = -x + k : (x, y) -> (k - y, k - x)

    -- Change of Center --
    Matrix<T> Af::about(const Matrix<T> &A, T p, T q)
    Returns the transformation A performed around (p, q) instead of the origin
    e.g. Af::about(Af::rot90(), p, q) rotates 90 degrees counter-clockwise around (p, q)

    -- Application --
    pair<T, T> Af::apply(const Matrix<T> &A, T x, T y)
    Returns the point (x, y) transformed by A
*/
