#pragma once
// snippet: manacher
vector<ll> manacher(const string &s) {
  ll n = s.size();
  vector<ll> R(n);
  ll c = 0, r = 0;
  while (c < n) {
    while (c - r >= 0 && c + r < n && s[c - r] == s[c + r]) r++;
    R[c] = r;
    ll k = 1;
    while (c - k >= 0 && k + R[c - k] < r) R[c + k] = R[c - k], k++;
    c += k, r -= k;
  }
  return R;
}
/*
    vector<ll> manacher(const string &s)
    Time Complexity: O(n)
    R[i] : the largest r such that s[i - r + 1, i + r) is a palindrome (its length is 2 * R[i] - 1)
    For even lengths too, put a separator between the characters (e.g. "abba" -> "a#b#b#a")
*/
