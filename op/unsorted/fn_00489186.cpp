// Unit:      unsorted/fn_00489186.cpp
// Functions: 0x00489186 to 0x00489331, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tState_TutorialSelector.h"

// HYPOTHESIS: a global matrix at 0x00915c90; its name is not known.
// FUNCTION: STARFLEETOP 0x0048917a
// FUNCTION: STARFLEETOP 0x00489383
tMatrix g_00915c90;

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
// The library's insertion sort for the same entries, which _Sort_0 calls through _Insertion_sort.
// FUNCTION: STARFLEETOP 0x00489210
template<>
void _Insertion_sort_1( fn_0048870a_entry* _F, fn_0048870a_entry* _L, fn_0048870a_entry* )
	{if (_F != _L)
		for (fn_0048870a_entry* _M = _F; ++_M != _L; )
			{fn_0048870a_entry _V = *_M;
			if (!(_V < *_F))
				_Unguarded_insert(_M, _V);
			else
				{copy_backward(_F, _M, _M + 1);
				*_F = _V; }}}
// FUNCTION: STARFLEETOP 0x004892c8
template<>
fn_0048870a_entry _Median( fn_0048870a_entry _X, fn_0048870a_entry _Y, fn_0048870a_entry _Z )
	{if (_X < _Y)
		return (_Y < _Z ? _Y : _X < _Z ? _Z : _X);
	else
		return (_X < _Z ? _X : _Y < _Z ? _Z : _Y); }
// FUNCTION: STARFLEETOP 0x00489331
template<>
fn_0048870a_entry* _Unguarded_partition( fn_0048870a_entry* _F, fn_0048870a_entry* _L, fn_0048870a_entry _Piv )
	{for (; ; ++_F)
		{for (; *_F < _Piv; ++_F)
			;
		for (; _Piv < *--_L; )
			;
		if (_L <= _F)
			return (_F);
		iter_swap(_F, _L); }}
}
