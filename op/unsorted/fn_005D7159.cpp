// Unit:      unsorted/fn_005D7159.cpp
// Functions: 0x005d7159 to 0x005d75b0, 6 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005d70c1_element.h"

// MATCH-ONLY: written as a specialization so the body sits in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x005d7268
template<> void _Unguarded_insert( fn_005d70c1_element* _L, fn_005d70c1_element _V, fn_005d70c1_predicate _P )
{
	for (fn_005d70c1_element* _M = _L; _P(_V, *--_M); _L = _M)
		*_L = *_M;
	*_L = _V;
}
}
