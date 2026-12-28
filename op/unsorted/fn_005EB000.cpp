// Unit:      unsorted/fn_005EB000.cpp
// Functions: 0x005eb34a to 0x005eb6d6, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005eb438_owner.h"
#include "unsorted/tMetaMapControl.h"
// The element and the vector are in unsorted/fn_005eb438_owner.h; empty lines keep the line numbers.










#include "unsorted/tAnimatingSprite.h"
#include <new>
#include "unsorted/c_0092e4a0_Object.h"
#include "unsorted/fn_005eb3c5_class.h"
#include "unsorted/tListBox_Base.h"

extern c_0092e4a0_Object g_0092e4a0;























































// HYPOTHESIS: a member that does not use this (0x005eaf85 loads ecx with its own); the image of one index of a named asset.
// FUNCTION: STARFLEETOP 0x005eb34a
c_tScrollBar_FieldA8 *tMovementArrow::fn_005eb34a( const char *name, int index )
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
