#pragma once
// snippet: matrix
template<typename U> struct PlusTimes {
  using T = U;
  static T add(T a, T b) { return a + b; }
  static T mul(T a, T b) { return a * b; }
  static T zero() { return 0; }
  static T one() { return 1; }
};

template<typename R> concept semiring = requires { R::zero(); R::one(); };
template<typename R> struct to_semiring { using type = PlusTimes<R>; };
template<semiring R> struct to_semiring<R> { using type = R; };

template<typename R, ll N = 0> struct Matrix {
  using U = typename to_semiring<R>::type;
  using T = typename U::T;
  ll h, w;
  conditional_t<N == 0, vector<T>, array<T, N * N>> A;

  Matrix() : Matrix(N, N) {}
  explicit Matrix(ll n) : Matrix(n, n) {}
  Matrix(ll h, ll w) : h(h), w(w) {
    if constexpr (N == 0) A.resize(h * w);
    else assert(h == N && w == N);
    ranges::fill(A, U::zero());
  }
  Matrix(initializer_list<vector<T>> init) : Matrix(init.size(), init.size() ? init.begin()->size() : 0) {
    auto it = A.begin();
    for (const auto &row : init) {
      assert((ll)row.size() == w);
      it = copy(all(row), it);
    }
  }

  static Matrix I(ll n = N) {
    Matrix res(n);
    rep (i, n) res[i][i] = U::one();
    return res;
  }

  span<T> operator[](ll i) { return span<T>(A).subspan(i * w, w); }
  span<const T> operator[](ll i) const { return span<const T>(A).subspan(i * w, w); }

  Matrix &operator+=(const Matrix &B) {
    assert(h == B.h && w == B.w);
    rep (i, h * w) A[i] = U::add(A[i], B.A[i]);
    return *this;
  }
  Matrix &operator-=(const Matrix &B) requires (!semiring<R>) {
    assert(h == B.h && w == B.w);
    rep (i, h * w) A[i] -= B.A[i];
    return *this;
  }
  Matrix &operator*=(const Matrix &B) { return *this = *this * B; }

  friend Matrix operator+(Matrix A, const Matrix &B) { return A += B; }
  friend Matrix operator-(Matrix A, const Matrix &B) requires (!semiring<R>) { return A -= B; }
  friend Matrix operator*(const Matrix &A, const Matrix &B) {
    assert(A.w == B.h);
    Matrix C(A.h, B.w);
    rep (i, A.h) mul(A.A.data() + i * A.w, B, C.A.data() + i * C.w);
    return C;
  }
  friend vector<T> operator*(const vector<T> &v, const Matrix &B) {
    assert((ll)v.size() == B.h);
    vector<T> res(B.w, U::zero());
    mul(v.data(), B, res.data());
    return res;
  }

  Matrix pow(ll k) const {
    assert(h == w);
    Matrix res = I(h), tmp = *this;
    for (; k > 0; k >>= 1) {
      if (k & 1) res *= tmp;
      if (k > 1) tmp *= tmp;
    }
    return res;
  }

private:
  static void mul(const T *a, const Matrix &B, T *c) {
    const ll n = N ? N : B.h, m = N ? N : B.w;
    rep (k, n) {
      if (a[k] == U::zero()) continue;
      const T *b = B.A.data() + k * m;
      rep (j, m) c[j] = U::add(c[j], U::mul(a[k], b[j]));
    }
  }
};
