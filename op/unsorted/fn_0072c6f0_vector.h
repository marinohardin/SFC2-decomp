//	fn_0072c6f0_vector.h: the vector whose pointer the wrapper at 0x0072c6f0 holds.
// Evidence:  that wrapper's destructor and its call in 0x00727d20

#pragma once

#include <vector>

// HYPOTHESIS: the vector whose _Destroy is 0x0072a7e0: 4-byte elements of unknown type, destroyed by
// 0x00729470. fn_0072A000.cpp claims that _Destroy for the object directory's vector of packets;
// whether this vector is one too is not known.
class fn_0072a7e0_elem { public: ~fn_0072a7e0_elem(); int f00; };
class fn_0072c6f0_vector : public std::vector< fn_0072a7e0_elem >
{
};
