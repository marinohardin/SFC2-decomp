//	unsorted/fn_005bc10e_vector.h
//
//	The function of this class is in unsorted/fn_005BC000.cpp.

#if !defined( fn_005bc10e_vector_h )
#define fn_005bc10e_vector_h

// HYPOTHESIS: a 32-byte element of another STL vector.
struct fn_005bc10e_elem
{
	char m00[0x20];
};

// HYPOTHESIS: an STL vector of 32-byte elements laid out like
// fn_005bc018_vector.
struct fn_005bc10e_vector
{
	char m00;
	fn_005bc10e_elem *_First;
	fn_005bc10e_elem *_Last;
	fn_005bc10e_elem *_End;

	// HYPOTHESIS: insert(_P, _M, _X).
	void FUN_0053bf12(fn_005bc10e_elem *_P, unsigned int _M, const fn_005bc10e_elem &_X);
	fn_005bc10e_elem *FUN_005bc10e(fn_005bc10e_elem *_P, const fn_005bc10e_elem &_X);
};

#endif
