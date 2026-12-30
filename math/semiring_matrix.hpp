#pragma once
// snippet: semiring_matrix
template<typename T,
         auto op_add,
         auto op_mul,
         auto e_add,
         auto e_mul>
struct SemiringMatrix {
  ll h, w;
  vector<T> A;

  SemiringMatrix() : h(0), w(0) {}
  SemiringMatrix(ll n) : h(n), w(n), A(n * n, e_add()) {}
  SemiringMatrix(ll n, ll m) : h(n), w(m), A(n * m, e_add()) {}
  SemiringMatrix(initializer_list<vector<T>> init) {
    h = init.size();
    w = (h > 0) ? init.begin()->size() : 0;
    A.reserve(h * w);
    for (const auto &row : init) A.insert(A.end(), row.begin(), row.end());
  }

  inline T *operator[](ll i) { return A.data() + i * w; }
  inline const T *operator[](ll i) const { return A.data() + i * w; }

  static SemiringMatrix I(ll n) {
    SemiringMatrix mat(n);
    rep (i, n) mat[i][i] = e_mul();
    return mat;
  }

  SemiringMatrix &operator+=(const SemiringMatrix &B) {
    assert(h == B.h && w == B.w);
    ll sz = A.size();
    rep (i, sz) A[i] = op_add(A[i], B.A[i]);
    return *this;
  }

  SemiringMatrix &operator*=(const SemiringMatrix &B) {
    ll n = h, m = B.w, p = w;
    assert(p == B.h);
    vector<T> C(n * m, e_add());
    rep (i, n) rep (k, p) {
      const T val = (*this)[i][k];
      if (val == e_add()) continue;
      rep (j, m) C[i * m + j] = op_add(C[i * m + j], op_mul(val, B[k][j]));
    }
    w = m;
    A.swap(C);
    return *this;
  }

  SemiringMatrix operator+(const SemiringMatrix &B) const { return (SemiringMatrix(*this) += B); }
  SemiringMatrix operator*(const SemiringMatrix &B) const { return (SemiringMatrix(*this) *= B); }

  SemiringMatrix pow(ll k) const {
    assert(h == w);
    SemiringMatrix res = SemiringMatrix::I(h);
    SemiringMatrix tmp = *this;
    while (k > 0) {
      if (k & 1) res *= tmp;
      tmp *= tmp;
      k >>= 1;
    }
    return res;
  }
};
