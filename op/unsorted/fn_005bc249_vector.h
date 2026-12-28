//	fn_005bc249_vector.h: the vector of 20-byte elements whose range erase is 0x005bc249.
// Evidence:  its own function (original file unknown)

#ifndef fn_005bc249_vector_h
#define fn_005bc249_vector_h 1

#include "unsorted/fn_005bb6fc_elem.h"

// HYPOTHESIS: an STL vector of 20-byte elements laid out like
// fn_005bc018_vector.
struct fn_005bc249_vector
{
	char m00;
	fn_005bc249_elem *_First;
	fn_005bc249_elem *_Last;
	fn_005bc249_elem *_End;

	fn_005bc249_elem *FUN_005bc249(fn_005bc249_elem *_F, fn_005bc249_elem *_L);
};

#endif	// fn_005bc249_vector_h
