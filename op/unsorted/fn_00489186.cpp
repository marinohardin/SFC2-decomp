// Unit:      unsorted/fn_00489186.cpp
// Functions: 0x00489186 to 0x00489331, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tState_TutorialSelector.h"

// The library's _Sort for the tutorial list's entries, which _Sort_0 at 0x004890d1 calls.
// MATCH-ONLY: written as a specialization so the body sits in this unit; it is the template's.
namespace std {
// The library's median and partition for the same entries (0x004892c8 and 0x00489331).
template<>
fn_0048870a_entry _Median( fn_0048870a_entry _X, fn_0048870a_entry _Y, fn_0048870a_entry _Z );
template<>
fn_0048870a_entry* _Unguarded_partition( fn_0048870a_entry* _F, fn_0048870a_entry* _L, fn_0048870a_entry _Piv );
// FUNCTION: STARFLEETOP 0x00489186
template<>
void _Sort( fn_0048870a_entry* _F, fn_0048870a_entry* _L, fn_0048870a_entry* )
	{for (; _SORT_MAX < _L - _F; )
		{fn_0048870a_entry* _M = _Unguarded_partition(_F, _L, _Median(fn_0048870a_entry(*_F),
			fn_0048870a_entry(*(_F + (_L - _F) / 2)), fn_0048870a_entry(*(_L - 1))));
		if (_L - _M <= _M - _F)
			_Sort(_M, _L, (fn_0048870a_entry*)0), _L = _M;
		else
			_Sort(_F, _M, (fn_0048870a_entry*)0), _F = _M; }}
}
