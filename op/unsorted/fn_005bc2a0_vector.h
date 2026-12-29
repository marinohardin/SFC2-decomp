//	unsorted/fn_005bc2a0_vector.h
//
//	The functions of this class are in unsorted/fn_005BC000.cpp.

#if !defined( fn_005bc2a0_vector_h )
#define fn_005bc2a0_vector_h

#include "unsorted/fn_005bc2cd_elem.h"

// HYPOTHESIS: the library's _Construct(_P, _V) for this element.
void FUN_005bd2ea(fn_005bc2cd_elem *_P, const fn_005bc2cd_elem &_V);

// HYPOTHESIS: an STL vector of 44-byte elements laid out like
// fn_005bc018_vector; the insert at 0x005bcb5b assigns with 0x005b676a, so
// its element is fn_005bc2cd_elem.
struct fn_005bc2a0_vector
{
	char m00;
	fn_005bc2cd_elem *_First;
	fn_005bc2cd_elem *_Last;
	fn_005bc2cd_elem *_End;

	unsigned int size() const
		{return (_First == 0 ? 0 : _Last - _First); }
	void _Destroy(fn_005bc2cd_elem *_F, fn_005bc2cd_elem *_L)
		{for (; _F != _L; ++_F)
			_F->~fn_005bc2cd_elem(); }
	fn_005bc2cd_elem *_Ucopy(const fn_005bc2cd_elem *_F, const fn_005bc2cd_elem *_L,
		fn_005bc2cd_elem *_P)
		{for (; _F != _L; ++_P, ++_F)
			FUN_005bd2ea(_P, *_F);
		return (_P); }
	void _Ufill(fn_005bc2cd_elem *_F, unsigned int _N, const fn_005bc2cd_elem &_X)
		{for (; 0 < _N; --_N, ++_F)
			FUN_005bd2ea(_F, _X); }
	// HYPOTHESIS: the library's allocate, fill and copy_backward, inlined.
	fn_005bc2cd_elem *_Allocate(int _N, fn_005bc2cd_elem *)
		{if (_N < 0)
			_N = 0;
		return ((fn_005bc2cd_elem *)operator new((unsigned int)_N * sizeof (fn_005bc2cd_elem))); }
	void _Fill(fn_005bc2cd_elem *_F, fn_005bc2cd_elem *_L, const fn_005bc2cd_elem &_X)
		{for (; _F != _L; ++_F)
			_F->FUN_005b676a(_X); }
	fn_005bc2cd_elem *_Copy_backward(fn_005bc2cd_elem *_F, fn_005bc2cd_elem *_L,
		fn_005bc2cd_elem *_X)
		{while (_F != _L)
			(--_X)->FUN_005b676a(*--_L);
		return (_X); }
	// HYPOTHESIS: insert(_P, _M, _X).
	void FUN_005bcb5b(fn_005bc2cd_elem *_P, unsigned int _M, const fn_005bc2cd_elem &_X);
	fn_005bc2cd_elem *FUN_005bc2a0(fn_005bc2cd_elem *_P, const fn_005bc2cd_elem &_X);
	// HYPOTHESIS: push_back(_X), from its caller 0x005ba598. Declared only.
	void fn_005bbebb(const fn_005bc2cd_elem &_X);
};

#endif
