#pragma once
// snippet: frac
struct Frac {
  ll num, den;

  Frac(__int128_t n = 0, __int128_t d = 1) {
    if (d == 0) {
      num = 1;
      den = 0;
    } else {
      if (d < 0) n = -n, d = -d;
      __int128_t g = gcd128(n < 0 ? -n : n, d);
      num = (ll)(n / g);
      den = (ll)(d / g);
    }
  }

  static __int128_t gcd128(__int128_t a, __int128_t b) {
    while (b) { a %= b; swap(a, b); }
    return a;
  }

  Frac operator-() const { return Frac(-(__int128_t)num, den); }

  friend Frac operator+(const Frac &a, const Frac &b) {
    return Frac((__int128_t)a.num * b.den + (__int128_t)b.num * a.den, (__int128_t)a.den * b.den);
  }
  friend Frac operator-(const Frac &a, const Frac &b) {
    return Frac((__int128_t)a.num * b.den - (__int128_t)b.num * a.den, (__int128_t)a.den * b.den);
  }
  friend Frac operator*(const Frac &a, const Frac &b) {
    return Frac((__int128_t)a.num * b.num, (__int128_t)a.den * b.den);
  }
  friend Frac operator/(const Frac &a, const Frac &b) {
    return Frac((__int128_t)a.num * b.den, (__int128_t)a.den * b.num);
  }

  Frac &operator+=(const Frac &f) { return *this = *this + f; }
  Frac &operator-=(const Frac &f) { return *this = *this - f; }
  Frac &operator*=(const Frac &f) { return *this = *this * f; }
  Frac &operator/=(const Frac &f) { return *this = *this / f; }

  auto operator<=>(const Frac &f) const {
    return (__int128_t)num * f.den <=> (__int128_t)f.num * den;
  }
  bool operator==(const Frac &f) const = default;

  friend ostream &operator<<(ostream &os, const Frac &f) {
    if (f.den == 0) return os << "INF";
    return os << f.num << "/" << f.den;
  }
};
