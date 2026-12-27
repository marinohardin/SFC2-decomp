//	unsorted/fn_005bce21_vector.h
//
//	The functions of this class are in unsorted/fn_005BC000.cpp.

#if !defined( fn_005bce21_vector_h )
#define fn_005bce21_vector_h

#include "unsorted/fn_005bb6fc_elem.h"

// HYPOTHESIS: a second STL vector instance over the same 24-byte element,
// laid out like fn_005bc018_vector; 0x005bce21 is its insert(_P, _M, _X).
struct fn_005bce21_vector
{
	char m00;
	fn_005bb6fc_elem *_First;
	fn_005bb6fc_elem *_Last;
	fn_005bb6fc_elem *_End;

	unsigned int size() const
		{return (_First == 0 ? 0 : _Last - _First); }
	void _Destroy(fn_005bb6fc_elem *_F, fn_005bb6fc_elem *_L)
		{for (; _F != _L; ++_F)
			_F->FUN_005bb6fc(); }
	fn_005bb6fc_elem *_Ucopy(const fn_005bb6fc_elem *_F, const fn_005bb6fc_elem *_L,
		fn_005bb6fc_elem *_P)
		{for (; _F != _L; ++_P, ++_F)
			FUN_005bd32e(_P, *_F);
		return (_P); }
	void _Ufill(fn_005bb6fc_elem *_F, unsigned int _N, const fn_005bb6fc_elem &_X)
		{for (; 0 < _N; --_N, ++_F)
			FUN_005bd32e(_F, _X); }
	// HYPOTHESIS: the library's allocate, fill and copy_backward, inlined.
	fn_005bb6fc_elem *_Allocate(int _N, fn_005bb6fc_elem *)
		{if (_N < 0)
			_N = 0;
		return ((fn_005bb6fc_elem *)operator new((unsigned int)_N * sizeof (fn_005bb6fc_elem))); }
	void _Fill(fn_005bb6fc_elem *_F, fn_005bb6fc_elem *_L, const fn_005bb6fc_elem &_X)
		{for (; _F != _L; ++_F)
			*_F = _X; }
	fn_005bb6fc_elem *_Copy_backward(fn_005bb6fc_elem *_F, fn_005bb6fc_elem *_L,
		fn_005bb6fc_elem *_X)
		{while (_F != _L)
			*--_X = *--_L;
		return (_X); }
	void FUN_005bc04b(const fn_005bb6fc_elem &_X);
	void FUN_005bce21(fn_005bb6fc_elem *_P, unsigned int _M, const fn_005bb6fc_elem &_X);
};

#endif
