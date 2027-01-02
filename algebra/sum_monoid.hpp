#pragma once
// snippet: sum_monoid
template<typename S> S sum_op(S a, S b) { return a + b; }
template<typename S> S sum_e() { return {}; }
