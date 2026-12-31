#pragma once
// snippet: point
template<typename T = ld> struct Point {
  T x, y;
  ll id;

  Point(T x = 0, T y = 0, ll id = -1) : x(x), y(y), id(id) {}

  Point  operator+() const { return *this; }
  Point  operator-() const { return Point(-x, -y, id); }
  Point  operator+(const Point &p) const { return Point(x + p.x, y + p.y, id); }
  Point  operator-(const Point &p) const { return Point(x - p.x, y - p.y, id); }
  Point  operator*(T s) const { return Point(x * s, y * s, id); }
  Point  operator/(T s) const { return Point(x / s, y / s, id); }
  T      operator*(const Point &p) const { return x * p.x + y * p.y; }
  T      operator^(const Point &p) const { return x * p.y - y * p.x; }
  Point &operator+=(const Point &p) { x += p.x; y += p.y; return *this; }
  Point &operator-=(const Point &p) { x -= p.x; y -= p.y; return *this; }
  Point &operator*=(T s) { x *= s; y *= s; return *this; }
  Point &operator/=(T s) { x /= s; y /= s; return *this; }

  T norm2() const { return x * x + y * y; }
  ld norm() const { return sqrtl(norm2()); }
  T dist2(const Point &p) const { return (*this - p).norm2(); }
  ld dist(const Point &p) const { return (*this - p).norm(); }

  Point rot90() const { return Point(-y, x, id); }
  Point<ld> rot(ld ang) const {
    return Point<ld>(x * cos(ang) - y * sin(ang), x * sin(ang) + y * cos(ang), id);
  }

  bool operator==(const Point &p) const { return x == p.x && y == p.y; }
  bool operator!=(const Point &p) const { return !(*this == p); }
  bool operator< (const Point &p) const { return x != p.x ? x < p.x : y < p.y; }
  bool operator<=(const Point &p) const { return *this < p || *this == p; }
  bool operator> (const Point &p) const { return p < *this; }
  bool operator>=(const Point &p) const { return p <= *this; }

  friend istream &operator>>(istream &is, Point &p) {
    is >> p.x >> p.y;
    return is;
  }
  friend ostream &operator<<(ostream &os, const Point &p) {
    output_value(os, p.x);
    os << ' ';
    output_value(os, p.y);
    return os;
  }
};
