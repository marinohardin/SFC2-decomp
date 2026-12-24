// Unit:      unsorted/fn_00489000.cpp
// Functions: 0x004890d1 to 0x004890d1, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tState_TutorialSelector.h"

// The library's _Sort_0 (std::sort's body) for the tutorial list's entries.
// MATCH-ONLY: written as a specialization so the body sits in this unit; it is the template's.
namespace std {
// The library's insertion sort for the same entries (0x00489210).
template<>
void _Insertion_sort_1( fn_0048870a_entry* _F, fn_0048870a_entry* _L, fn_0048870a_entry* );
// FUNCTION: STARFLEETOP 0x004890d1
template<>
void _Sort_0( fn_0048870a_entry* _F, fn_0048870a_entry* _L, fn_0048870a_entry* )
{
	if (_L - _F <= _SORT_MAX)
		_Insertion_sort(_F, _L);
	else
		{_Sort(_F, _L, (fn_0048870a_entry*)0);
		_Insertion_sort(_F, _F + _SORT_MAX);
		for (_F += _SORT_MAX; _F != _L; ++_F)
			_Unguarded_insert(_F, fn_0048870a_entry(*_F)); }
}
}
