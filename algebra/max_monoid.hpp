#pragma once
// snippet: max_monoid
template<typename S> S max_op(S a, S b) { return max(a, b); }
template<typename S> S max_e() { return -inf; }
