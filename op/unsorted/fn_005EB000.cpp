// Unit:      unsorted/fn_005EB000.cpp
// Functions: 0x005eb34a to 0x005eb6d6, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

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
#include "unsorted/tAnimatingSprite.h"
#include <new>
#include "unsorted/c_0092e4a0_Object.h"
#include "unsorted/fn_005eb3c5_class.h"
#include "unsorted/tListBox_Base.h"

extern c_0092e4a0_Object g_0092e4a0;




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

// HYPOTHESIS: a free function (it does not use this); the image of one index of a named asset.
// FUNCTION: STARFLEETOP 0x005eb34a
c_tScrollBar_FieldA8 *__stdcall fn_005eb34a( const char *name, int index )
{
	c_00677060_Result *found = g_00c69100.fn_00677060( g_0092e4a0.fn_004d467a( name ) );
	return g_00c69100.fn_00677380( found->field_128[ index ] );
}

// FUNCTION: STARFLEETOP 0x005eb37e
fn_005eb3c5_class::fn_005eb3c5_class( int param_1, const tHexPoint& param_2, const tHexPoint& param_3, int param_4 )
	: field_0( param_1 ), field_4( param_2 ), field_18( param_3 ), field_2c( param_4 )
{
}

// FUNCTION: STARFLEETOP 0x005eb3c5
fn_005eb3c5_class::fn_005eb3c5_class()
	: field_0( -1 ), field_4( -1, -1 ), field_18( -1, -1 ), field_2c( -1 )
{
}

// FUNCTION: STARFLEETOP 0x005eb407
bool fn_005eb3c5_class::fn_005eb407()
{
	if( field_4.fn_005b6a5c( 0, 0 ) && field_18.fn_005b6a5c( 0, 0 ) && field_2c != -1 )
		return true;
	return false;
}

// FUNCTION: STARFLEETOP 0x005eb438
int fn_005eb438_owner::fn_005eb438(int a1)
{
	return fn_005eb4a0(m_8, 1, a1);
}

// HYPOTHESIS: the STL vector's erase(_F, _L).
// FUNCTION: STARFLEETOP 0x005eb449
fn_005eb4a0_elem *fn_005eb438_owner::fn_005eb449(fn_005eb4a0_elem *_F, fn_005eb4a0_elem *_L)
{
	fn_005eb4a0_elem *_S = _Copy(_L, m_8, _F);
	_Destroy(_S, m_8);
	m_8 = _S;
	return (_F);
}

// MATCH-ONLY: the original sets no return value, and 0x005eb438 returns this call's result.
#pragma warning(disable: 4716)
// HYPOTHESIS: the STL vector's insert(_P, _M, _X).
// FUNCTION: STARFLEETOP 0x005eb4a0
int fn_005eb438_owner::fn_005eb4a0(fn_005eb4a0_elem *_P, unsigned int _M, int a3)
{
	const fn_005eb4a0_elem &_X = *(const fn_005eb4a0_elem *)a3;
	if ((unsigned int)(_End - m_8) < _M)
		{unsigned int _N = size() + (_M < size() ? size() : _M);
		fn_005eb4a0_elem *_S = _Allocate(_N, (fn_005eb4a0_elem *)0);
		fn_005eb4a0_elem *_Q = _Ucopy(_First, _P, _S);
		_Ufill(_Q, _M, _X);
		_Ucopy(_P, m_8, _Q + _M);
		_Destroy(_First, m_8);
		operator delete(_First);
		_End = _S + _N;
		m_8 = _S + size() + _M;
		_First = _S; }
	else if ((unsigned int)(m_8 - _P) < _M)
		{_Ucopy(_P, m_8, _P + _M);
		_Ufill(m_8, _M - (m_8 - _P), _X);
		_Fill(_P, m_8, _X);
		m_8 += _M; }
	else if (0 < _M)
		{_Ucopy(m_8 - _M, m_8, m_8);
		_Copy_backward(_P, m_8 - _M, m_8);
		_Fill(_P, _P + _M, _X);
		m_8 += _M; }
}
#pragma warning(default: 4716)

// HYPOTHESIS: the element is a tAnimatingSprite, by the copy constructor called.
// FUNCTION: STARFLEETOP 0x005eb6d6
void fn_005eb6d6(fn_005eb4a0_elem *_P, const fn_005eb4a0_elem &_V)
{
	new ((void*)_P) tAnimatingSprite(*(const tAnimatingSprite*)&_V);
}
