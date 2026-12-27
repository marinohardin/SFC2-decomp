//	unsorted/fn_005bc018_vector.h
//
//	The functions of this class are in unsorted/fn_005BC000.cpp.

#if !defined( fn_005bc018_vector_h )
#define fn_005bc018_vector_h

#include "unsorted/fn_005bb6fc_elem.h"

// HYPOTHESIS: an STL vector of 24-byte elements (allocator byte at +0,
// first/last/end at +4/+8/+0xc); this is its _Tidy.
struct fn_005bc018_vector
{
	char m00;
	fn_005bb6fc_elem *_First;
	fn_005bb6fc_elem *_Last;
	fn_005bb6fc_elem *_End;

	void FUN_005bc018();
	// HYPOTHESIS: insert(_P, _M, _X).
	void FUN_0053bcbe(fn_005bb6fc_elem *_P, unsigned int _M, const fn_005bb6fc_elem &_X);
	fn_005bb6fc_elem *FUN_005bc0de(fn_005bb6fc_elem *_P, const fn_005bb6fc_elem &_X);
};

#endif
