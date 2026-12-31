// Unit:      unsorted/fn_005AFC2D.cpp
// Functions: 0x005afc2d to 0x005aff7a, 6 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <algorithm>

#include "unsorted/tHexPoint.h"
#include "unsorted/tServCharacter.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005afc21
void fn_005afc21()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the library's sort helpers (<algorithm>), instantiated for characters; the
// predicate's type is taken to be a function pointer, as at 0x005afb95.
typedef bool (*fn_005afb95_predicate)( const tServCharacter&, const tServCharacter& );

// The same helpers' predicate over points, as at 0x005afac3.
typedef bool (*fn_005afac3_predicate)( const tHexPoint&, const tHexPoint& );

// MATCH-ONLY: written as specializations so the body sits in this unit.
namespace std
{
template<> tServCharacter _Median( tServCharacter _X, tServCharacter _Y, tServCharacter _Z, fn_005afb95_predicate _P );
template<> tServCharacter* _Unguarded_partition( tServCharacter* _F, tServCharacter* _L, tServCharacter _Piv, fn_005afb95_predicate _P );

template<> tHexPoint _Median( tHexPoint _X, tHexPoint _Y, tHexPoint _Z, fn_005afac3_predicate _P );
template<> tHexPoint* _Unguarded_partition( tHexPoint* _F, tHexPoint* _L, tHexPoint _Piv, fn_005afac3_predicate _P );

// FUNCTION: STARFLEETOP 0x005afc2d
template<> void _Sort( tHexPoint* _F, tHexPoint* _L, fn_005afac3_predicate _P, tHexPoint* )
{
	for (; _SORT_MAX < _L - _F; )
		{tHexPoint* _M = _Unguarded_partition(_F, _L, _Median(tHexPoint(*_F),
			tHexPoint(*(_F + (_L - _F) / 2)), tHexPoint(*(_L - 1)), _P), _P);
		if (_L - _M <= _M - _F)
			_Sort(_M, _L, _P, (tHexPoint*)0), _L = _M;
		else
			_Sort(_F, _M, _P, (tHexPoint*)0), _F = _M; }
}

// FUNCTION: STARFLEETOP 0x005afd17
template<> void _Unguarded_insert( tHexPoint* _L, tHexPoint _V, bool (*_P)( const tHexPoint&, const tHexPoint& ) )
{
	for (tHexPoint* _M = _L; _P(_V, *--_M); _L = _M)
		*_L = *_M;
	*_L = _V;
}

// FUNCTION: STARFLEETOP 0x005afd6f
template<> void _Sort( tServCharacter* _F, tServCharacter* _L, fn_005afb95_predicate _P, tServCharacter* )
{
	for (; _SORT_MAX < _L - _F; )
		{tServCharacter* _M = _Unguarded_partition(_F, _L, _Median(tServCharacter(*_F),
			tServCharacter(*(_F + (_L - _F) / 2)), tServCharacter(*(_L - 1)), _P), _P);
		if (_L - _M <= _M - _F)
			_Sort(_M, _L, _P, (tServCharacter*)0), _L = _M;
		else
			_Sort(_F, _M, _P, (tServCharacter*)0), _F = _M; }
}

// FUNCTION: STARFLEETOP 0x005afe7e
template<> void _Unguarded_insert( tServCharacter* _L, tServCharacter _V, fn_005afb95_predicate _P )
{
	for (tServCharacter* _M = _L; _P(_V, *--_M); _L = _M)
		*_L = *_M;
	*_L = _V;
}

// FUNCTION: STARFLEETOP 0x005afedf
template<> void _Insertion_sort_1( tHexPoint* _F, tHexPoint* _L, fn_005afac3_predicate _P, tHexPoint* )
{
	if (_F != _L)
		for (tHexPoint* _M = _F; ++_M != _L; )
			{tHexPoint _V = *_M;
			if (!_P(_V, *_F))
				_Unguarded_insert(_M, _V, _P);
			else
				{copy_backward(_F, _M, _M + 1);
				*_F = _V; }}
}

// FUNCTION: STARFLEETOP 0x005aff7a
template<> tHexPoint _Median( tHexPoint _X, tHexPoint _Y, tHexPoint _Z, fn_005afac3_predicate _P )
{
	if (_P(_X, _Y))
		return (_P(_Y, _Z) ? _Y : _P(_X, _Z) ? _Z : _X);
	else
		return (_P(_X, _Z) ? _X : _P(_Y, _Z) ? _Z : _Y);
}
}
