//	fn_005bc138_vector.h: the vector of 4-byte elements whose insert is 0x005bc138.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005bc138_vector_h
#define fn_005bc138_vector_h 1

// HYPOTHESIS: a 4-byte element of another STL vector.
struct fn_005bc138_elem
{
	char m00[0x4];
};

// HYPOTHESIS: an STL vector of 4-byte elements laid out like
// fn_005bc018_vector.
struct fn_005bc138_vector
{
	char m00;
	fn_005bc138_elem *_First;
	fn_005bc138_elem *_Last;
	fn_005bc138_elem *_End;

	// HYPOTHESIS: insert(_P, _M, _X).
	void FUN_00427883(fn_005bc138_elem *_P, unsigned int _M, const fn_005bc138_elem &_X);
	fn_005bc138_elem *FUN_005bc138(fn_005bc138_elem *_P, const fn_005bc138_elem &_X);
	// HYPOTHESIS: operator[](_P0).
	fn_005bc138_elem &fn_005ff7b8(unsigned int _P0);
};

#endif // fn_005bc138_vector_h
