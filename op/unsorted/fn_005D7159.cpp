// Unit:      unsorted/fn_005D7159.cpp
// Functions: 0x005d7159 to 0x005d75b0, 6 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005d70c1_element.h"
#include <stdlib.h>

// HYPOTHESIS: the atexit registration of a global whose destructor is the empty one at 0x004bd431.
void fn_004bd431();

// HYPOTHESIS: arranges at exit the cleanup at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005d714d
void fn_005d714d()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the library's sort helpers (<algorithm>), instantiated for the campaign record.
// MATCH-ONLY: written as specializations so the bodies sit in this unit.
namespace std
{
template<> fn_005d70c1_element _Median( fn_005d70c1_element _X, fn_005d70c1_element _Y, fn_005d70c1_element _Z, fn_005d70c1_predicate _P );
template<> void _Insertion_sort_1( fn_005d70c1_element* _F, fn_005d70c1_element* _L, fn_005d70c1_predicate _P, fn_005d70c1_element* );
template<> fn_005d70c1_element* _Unguarded_partition( fn_005d70c1_element* _F, fn_005d70c1_element* _L, fn_005d70c1_element _Piv, fn_005d70c1_predicate _P );
template<> void _Iter_swap( fn_005d70c1_element* _X, fn_005d70c1_element* _Y, fn_005d70c1_element* );

// FUNCTION: STARFLEETOP 0x005d7159
template<> void _Sort( fn_005d70c1_element* _F, fn_005d70c1_element* _L, fn_005d70c1_predicate _P, fn_005d70c1_element* )
{
	for (; _SORT_MAX < _L - _F; )
		{fn_005d70c1_element* _M = _Unguarded_partition(_F, _L, _Median(fn_005d70c1_element(*_F),
			fn_005d70c1_element(*(_F + (_L - _F) / 2)), fn_005d70c1_element(*(_L - 1)), _P), _P);
		if (_L - _M <= _M - _F)
			_Sort(_M, _L, _P, (fn_005d70c1_element*)0), _L = _M;
		else
			_Sort(_F, _M, _P, (fn_005d70c1_element*)0), _F = _M; }
}

// FUNCTION: STARFLEETOP 0x005d7268
template<> void _Unguarded_insert( fn_005d70c1_element* _L, fn_005d70c1_element _V, fn_005d70c1_predicate _P )
{
	for (fn_005d70c1_element* _M = _L; _P(_V, *--_M); _L = _M)
		*_L = *_M;
	*_L = _V;
}

// FUNCTION: STARFLEETOP 0x005d72db
template<> void _Insertion_sort_1( fn_005d70c1_element* _F, fn_005d70c1_element* _L, fn_005d70c1_predicate _P, fn_005d70c1_element* )
{
	if (_F != _L)
		for (fn_005d70c1_element* _M = _F; ++_M != _L; )
			{fn_005d70c1_element _V = *_M;
			if (!_P(_V, *_F))
				_Unguarded_insert(_M, _V, _P);
			else
				{copy_backward(_F, _M, _M + 1);
				*_F = _V; }}
}

// FUNCTION: STARFLEETOP 0x005d73bd
template<> fn_005d70c1_element _Median( fn_005d70c1_element _X, fn_005d70c1_element _Y, fn_005d70c1_element _Z, fn_005d70c1_predicate _P )
{
	if (_P(_X, _Y))
		return (_P(_Y, _Z) ? _Y : _P(_X, _Z) ? _Z : _X);
	else
		return (_P(_X, _Z) ? _X : _P(_Y, _Z) ? _Z : _Y);
}

// FUNCTION: STARFLEETOP 0x005d752d
template<> fn_005d70c1_element* _Unguarded_partition( fn_005d70c1_element* _F, fn_005d70c1_element* _L, fn_005d70c1_element _Piv, fn_005d70c1_predicate _P )
{
	for (; ; ++_F)
		{for (; _P(*_F, _Piv); ++_F)
			;
		for (; _P(_Piv, *--_L); )
			;
		if (_L <= _F)
			return (_F);
		iter_swap(_F, _L); }
}

// FUNCTION: STARFLEETOP 0x005d75b0
template<> void _Iter_swap( fn_005d70c1_element* _X, fn_005d70c1_element* _Y, fn_005d70c1_element* )
{
	fn_005d70c1_element _Tmp = *_X;
	*_X = *_Y, *_Y = _Tmp;
}
}
