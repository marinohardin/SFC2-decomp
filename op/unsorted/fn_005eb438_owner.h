//	fn_005eb438_owner.h: the vector whose push_back is 0x005eb438, and its element.
//
#if !defined( fn_005eb438_owner_h )
#define fn_005eb438_owner_h

// HYPOTHESIS: a 56-byte element with a virtual destructor in vtable slot 0.
struct fn_005eb4a0_elem
{
	virtual ~fn_005eb4a0_elem();

	char m04[0x34];
};

// HYPOTHESIS: the library's _Construct(_P, _V) for this element.
void fn_005eb6d6(fn_005eb4a0_elem *_P, const fn_005eb4a0_elem &_V);

// HYPOTHESIS: 0x005e1cfb is the element's assignment operator.
#include "unsorted/fn_005e1cfb_owner.h"

// HYPOTHESIS: the owner is an STL vector of these elements (first/last/end at
// +4/+8/+0xc, m_8 being last); 0x005eb438 is its push_back.
class fn_005eb438_owner
{
public:
	int fn_005eb438(int a1);

	unsigned int size() const
		{return (_First == 0 ? 0 : m_8 - _First); }
	void _Destroy(fn_005eb4a0_elem *_F, fn_005eb4a0_elem *_L)
		{for (; _F != _L; ++_F)
			_F->~fn_005eb4a0_elem(); }
	fn_005eb4a0_elem *_Ucopy(const fn_005eb4a0_elem *_F, const fn_005eb4a0_elem *_L,
		fn_005eb4a0_elem *_P)
		{for (; _F != _L; ++_P, ++_F)
			fn_005eb6d6(_P, *_F);
		return (_P); }
	void _Ufill(fn_005eb4a0_elem *_F, unsigned int _N, const fn_005eb4a0_elem &_X)
		{for (; 0 < _N; --_N, ++_F)
			fn_005eb6d6(_F, _X); }
	// HYPOTHESIS: the library's allocate, fill and copy_backward, inlined.
	fn_005eb4a0_elem *_Allocate(int _N, fn_005eb4a0_elem *)
		{if (_N < 0)
			_N = 0;
		return ((fn_005eb4a0_elem *)operator new((unsigned int)_N * sizeof (fn_005eb4a0_elem))); }
	void _Fill(fn_005eb4a0_elem *_F, fn_005eb4a0_elem *_L, const fn_005eb4a0_elem &_X)
		{for (; _F != _L; ++_F)
			((fn_005e1cfb_owner *)_F)->fn_005e1cfb((int)&_X); }
	fn_005eb4a0_elem *_Copy_backward(fn_005eb4a0_elem *_F, fn_005eb4a0_elem *_L,
		fn_005eb4a0_elem *_X)
		{while (_F != _L)
			{--_X;
			--_L;
			((fn_005e1cfb_owner *)_X)->fn_005e1cfb((int)_L); }
		return (_X); }
	// HYPOTHESIS: the library's copy, inlined; 0x005e1cfb assigns the element.
	fn_005eb4a0_elem *_Copy(fn_005eb4a0_elem *_F, fn_005eb4a0_elem *_L,
		fn_005eb4a0_elem *_X)
		{for (; _F != _L; ++_X, ++_F)
			((fn_005e1cfb_owner *)_X)->fn_005e1cfb((int)_F);
		return (_X); }
	fn_005eb4a0_elem *fn_005eb449(fn_005eb4a0_elem *_F, fn_005eb4a0_elem *_L);
	// HYPOTHESIS: insert(_P, _M, _X); declared int for 0x005eb438's return.
	int fn_005eb4a0(fn_005eb4a0_elem *_P, unsigned int _M, int a3);

	char	m00;
	fn_005eb4a0_elem	*_First;
	fn_005eb4a0_elem	*m_8;
	fn_005eb4a0_elem	*_End;
};

#endif
