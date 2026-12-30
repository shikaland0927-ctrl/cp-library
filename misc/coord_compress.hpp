#pragma once
// snippet: cc
template<typename T = ll> struct CoordCompress {
  vector<T> xs;
  bool built = false;

  CoordCompress() {}
  CoordCompress(const vector<T> &v) : xs(v) {}

  void add(T x) {
    xs.eb(x);
    built = false;
  }

  void build() {
    if (built) return;
    sort(all(xs));
    xs.erase(unique(all(xs)), xs.end());
    built = true;
  }

  ll operator()(T x) {
    build();
    return lb(all(xs), x) - xs.begin();
  }

  T operator[](ll i) {
    build();
    return xs[i];
  }

  ll size() {
    build();
    return xs.size();
  }
};
