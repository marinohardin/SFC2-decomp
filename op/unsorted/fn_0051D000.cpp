// Unit:      unsorted/fn_0051D000.cpp
// Functions: 0x0051d1af to 0x0051d1af, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <algorithm>
#include <functional>

#include "unsorted/fn_0051cb7d_element.h"
#include "unsorted/tAIAdmiral.h"

// The library's _Sort_0 (<algorithm>, the body of std::sort) for the records 0x0051bfdc sorts.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// MATCH-ONLY: 0x0051d354 is claimed without the predicate and over fn_0051cb7d_element, the same
// 0x1a0 bytes; the call here passes the predicate too, so it goes through a cast.
namespace std
{
typedef void (*fn_0051d354_plain)( fn_0051cb7d_element*, fn_0051cb7d_element*, fn_0051cb7d_element* );
typedef void (*fn_0051d354_call)( fn_0051bfdc_Record*, fn_0051bfdc_Record*, greater<fn_0051bfdc_Record>, fn_0051bfdc_Record* );

template<> void _Insertion_sort_1( fn_0051cb7d_element* _F, fn_0051cb7d_element* _L, fn_0051cb7d_element* );
template<> void _Sort( fn_0051bfdc_Record* _F, fn_0051bfdc_Record* _L, greater<fn_0051bfdc_Record> _P, fn_0051bfdc_Record* );

// FUNCTION: STARFLEETOP 0x0051d1af
template<> void _Sort_0( fn_0051bfdc_Record* _F, fn_0051bfdc_Record* _L, greater<fn_0051bfdc_Record> _P, fn_0051bfdc_Record* )
{
	if (_L - _F <= _SORT_MAX)
		((fn_0051d354_call)(fn_0051d354_plain)_Insertion_sort_1)(_F, _L, _P, (fn_0051bfdc_Record*)0);
	else
	{
		_Sort(_F, _L, _P, (fn_0051bfdc_Record*)0);
		((fn_0051d354_call)(fn_0051d354_plain)_Insertion_sort_1)(_F, _F + _SORT_MAX, _P, (fn_0051bfdc_Record*)0);
		for (_F += _SORT_MAX; _F != _L; ++_F)
			_Unguarded_insert(_F, fn_0051bfdc_Record(*_F), _P);
	}
}
}
