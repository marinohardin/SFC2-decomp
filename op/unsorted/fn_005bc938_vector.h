//	unsorted/fn_005bc938_vector.h
//
//	The vector whose insert is 0x005bc938, claimed in unsorted/fn_005BC000.cpp.

#if !defined( fn_005bc938_vector_h )
#define fn_005bc938_vector_h

#include "unsorted/fn_005bc938_elem.h"

// HYPOTHESIS: an STL vector of 32-byte elements laid out like
// fn_005bc018_vector.
struct fn_005bc938_vector
{
	char m00;
	fn_005bc938_elem *_First;
	fn_005bc938_elem *_Last;
	fn_005bc938_elem *_End;

	unsigned int size() const
		{return (_First == 0 ? 0 : _Last - _First); }
	void _Destroy(fn_005bc938_elem *_F, fn_005bc938_elem *_L)
		{for (; _F != _L; ++_F)
			_F->FUN_005aae47(); }
	fn_005bc938_elem *_Ucopy(const fn_005bc938_elem *_F, const fn_005bc938_elem *_L,
		fn_005bc938_elem *_P)
		{for (; _F != _L; ++_P, ++_F)
			FUN_005ab4ac(_P, *_F);
		return (_P); }
	void _Ufill(fn_005bc938_elem *_F, unsigned int _N, const fn_005bc938_elem &_X)
		{for (; 0 < _N; --_N, ++_F)
			FUN_005ab4ac(_F, _X); }
	// HYPOTHESIS: the library's allocate, fill and copy_backward, inlined.
	fn_005bc938_elem *_Allocate(int _N, fn_005bc938_elem *)
		{if (_N < 0)
			_N = 0;
		return ((fn_005bc938_elem *)operator new((unsigned int)_N * sizeof (fn_005bc938_elem))); }
	void _Fill(fn_005bc938_elem *_F, fn_005bc938_elem *_L, const fn_005bc938_elem &_X)
		{for (; _F != _L; ++_F)
			_F->FUN_005ab4d9(_X); }
	fn_005bc938_elem *_Copy_backward(fn_005bc938_elem *_F, fn_005bc938_elem *_L,
		fn_005bc938_elem *_X)
		{while (_F != _L)
			(--_X)->FUN_005ab4d9(*--_L);
		return (_X); }
	void FUN_005bc938(fn_005bc938_elem *_P, unsigned int _M, const fn_005bc938_elem &_X);
};

#endif
