//	fn_0060504a_vector.h: the vector 0x0060504a inserts into; its unit is unsorted/fn_00605000.cpp.

#ifndef fn_0060504a_vector_h
#define fn_0060504a_vector_h 1

#include "unsorted/fn_00571a58_owner.h"

// HYPOTHESIS: an STL vector of 4-byte elements (the first pointer at +0x04, as the library lays it
// out); the owner and the element type are unknown.
struct fn_0060504a_elem
{
	char	m00[0x4];
};

struct fn_0060504a_vector
{
	char	m00;
	fn_0060504a_elem	*_First;
	fn_0060504a_elem	*_Last;
	fn_0060504a_elem	*_End;

	// HYPOTHESIS: insert(_P, _M, _X).
	// MATCH-ONLY: names the folded copy 0x005de471 by the class that claims it.
	void fn_005de471(fn_0060504a_elem *_P, unsigned int _M, const fn_0060504a_elem &_X)
	{
		((fn_00571a58_owner*)this)->fn_005de471((fn_00571a58_inner*)_P, _M, (int)&_X);
	}
	fn_0060504a_elem *fn_0060504a(fn_0060504a_elem *_P, const fn_0060504a_elem &_X);
};

#endif	// fn_0060504a_vector_h
