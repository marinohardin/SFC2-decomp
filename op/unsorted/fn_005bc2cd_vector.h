//	unsorted/fn_005bc2cd_vector.h
//
//	The function of this class is in unsorted/fn_005BC000.cpp.

#if !defined( fn_005bc2cd_vector_h )
#define fn_005bc2cd_vector_h

#include "unsorted/fn_005bc2cd_elem.h"

// HYPOTHESIS: an STL vector of 44-byte elements laid out like
// fn_005bc018_vector.
struct fn_005bc2cd_vector
{
	char m00;
	fn_005bc2cd_elem *_First;
	fn_005bc2cd_elem *_Last;
	fn_005bc2cd_elem *_End;

	fn_005bc2cd_elem *FUN_005bc2cd(fn_005bc2cd_elem *_F, fn_005bc2cd_elem *_L);
};

#endif
