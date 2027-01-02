#pragma once
// snippet: min_monoid
template<typename S> S min_op(S a, S b) { return min(a, b); }
template<typename S> S min_e() { return inf; }
