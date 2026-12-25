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
/*
    -- Constructor --
    (1) CoordCompress<T = ll> cc
    (2) CoordCompress cc(const vector<T> &v)
    Time Complexity: O(1) / O(N)

    -- Add a Value --
    void cc.add(T x)
    Time Complexity: Amortized O(1)
    Can also be called after the queries below (the values are sorted again on the next query).

    -- Queries --
    The first query after the constructor or add sorts the values in O(N log N).

    ll cc(T x)
    Time Complexity: O(log N)
    Returns the 0-indexed rank of x among the distinct values.
    If x has not been added, returns the rank of the smallest value >= x (cc.size() if there is none),
    so the values in [l, r) correspond to the ranks in [cc(l), cc(r)).

    T cc[ll i]
    Time Complexity: O(1)
    Returns the i-th smallest distinct value (0 <= i < cc.size()).

    ll cc.size()
    Time Complexity: O(1)
    Returns the number of distinct values.

    -- Example --
    CoordCompress cc(A);
    for (ll &x : A) x = cc(x);
*/
