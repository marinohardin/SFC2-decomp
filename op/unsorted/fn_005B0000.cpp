// Unit:      unsorted/fn_005B0000.cpp
// Functions: 0x005b004c to 0x005b0439, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005aeb4d_element.h"
#include "unsorted/nAsyncMapProcedures__tMoveAIs.h"

#include <algorithm>
#include <string>

// The library's _Iter_swap (<algorithm>) over the 0x20-byte elements of 0x005afb2f.
// HYPOTHESIS: fn_005aeb4d_element and fn_005bb6fc_element are taken to be one class: the copy
// is built by the first one's copy constructor (0x005aeb4d) and assigned by the second one's
// operator= (0x005afa7b).
// MATCH-ONLY: written as a specialization so the body sits in this unit; the casts name the
// two halves of the class.
namespace std
{
template<> void _Iter_swap( tHexPoint* _X, tHexPoint* _Y, tHexPoint* );
template<> void _Iter_swap( tServCharacter* _X, tServCharacter* _Y, tServCharacter* );
template<> void iter_swap( tHexPoint* _X, tHexPoint* _Y );
template<> void iter_swap( tServCharacter* _X, tServCharacter* _Y );
template<> void _Unguarded_insert( tServCharacter* _L, tServCharacter _V, bool (*_P)( const tServCharacter&, const tServCharacter& ) );

// The library's _Unguarded_partition (<algorithm>) over points.
// FUNCTION: STARFLEETOP 0x005b004c
template<> tHexPoint* _Unguarded_partition( tHexPoint* _F, tHexPoint* _L, tHexPoint _Piv, bool (*_P)( const tHexPoint&, const tHexPoint& ) )
{
	for (; ; ++_F)
	{
		for (; _P(*_F, _Piv); ++_F)
			;
		for (; _P(_Piv, *--_L); )
			;
		if (_L <= _F)
			return (_F);
		iter_swap(_F, _L);
	}
}

// FUNCTION: STARFLEETOP 0x005b00af
template<> void _Iter_swap( fn_005bb6fc_element* _X, fn_005bb6fc_element* _Y, fn_005bb6fc_element* )
{
	fn_005aeb4d_element _Tmp = *(fn_005aeb4d_element*)_X;
	*_X = *_Y, *_Y = *(fn_005bb6fc_element*)&_Tmp;
}

// The library's _Insertion_sort_1 over characters, which 0x005afb95 calls.
// FUNCTION: STARFLEETOP 0x005b00fa
template<> void _Insertion_sort_1( tServCharacter* _F, tServCharacter* _L, bool (*_P)( const tServCharacter&, const tServCharacter& ), tServCharacter* )
{
	if (_F != _L)
		for (tServCharacter* _M = _F; ++_M != _L; )
			{tServCharacter _V = *_M;
			if (!_P(_V, *_F))
				_Unguarded_insert(_M, _V, _P);
			else
				{copy_backward(_F, _M, _M + 1);
				*_F = _V; }}
}

// The library's _Median over characters, which 0x005afd6f calls.
// FUNCTION: STARFLEETOP 0x005b01cd
template<> tServCharacter _Median( tServCharacter _X, tServCharacter _Y, tServCharacter _Z, bool (*_P)( const tServCharacter&, const tServCharacter& ) )
{
	if (_P(_X, _Y))
		return (_P(_Y, _Z) ? _Y : _P(_X, _Z) ? _Z : _X);
	else
		return (_P(_X, _Z) ? _X : _P(_Y, _Z) ? _Z : _Y);
}

// The library's iter_swap over points.
// MATCH-ONLY: written as specializations, which the original calls out of line.
// FUNCTION: STARFLEETOP 0x005b0334
template<> void iter_swap( tHexPoint* _X, tHexPoint* _Y )
{
	_Iter_swap(_X, _Y, _Val_type(_X));
}

// _Unguarded_partition over characters.
// FUNCTION: STARFLEETOP 0x005b02c6
template<> tServCharacter* _Unguarded_partition( tServCharacter* _F, tServCharacter* _L, tServCharacter _Piv, bool (*_P)( const tServCharacter&, const tServCharacter& ) )
{
	for (; ; ++_F)
	{
		for (; _P(*_F, _Piv); ++_F)
			;
		for (; _P(_Piv, *--_L); )
			;
		if (_L <= _F)
			return (_F);
		iter_swap(_F, _L);
	}
}

// The library's iter_swap over characters.
// FUNCTION: STARFLEETOP 0x005b0347
template<> void iter_swap( tServCharacter* _X, tServCharacter* _Y )
{
	_Iter_swap(_X, _Y, _Val_type(_X));
}

// The same helper over points.
// FUNCTION: STARFLEETOP 0x005b035a
template<> void _Iter_swap( tHexPoint* _X, tHexPoint* _Y, tHexPoint* )
{
	tHexPoint _Tmp = *_X;
	*_X = *_Y, *_Y = _Tmp;
}

// The same helper over characters.
// FUNCTION: STARFLEETOP 0x005b03a5
template<> void _Iter_swap( tServCharacter* _X, tServCharacter* _Y, tServCharacter* )
{
	tServCharacter _Tmp = *_X;
	*_X = *_Y, *_Y = _Tmp;
}
};

// HYPOTHESIS: a global std::string at 0x00c38818; its name is not known.
// FUNCTION: STARFLEETOP 0x005b0445
// FUNCTION: STARFLEETOP 0x005b0439
// FUNCTION: STARFLEETOP 0x005b0406
std::string g_00c38818 = "MetaViewPortHandlerNameC";
