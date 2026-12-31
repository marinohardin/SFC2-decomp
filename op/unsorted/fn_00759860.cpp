// Unit:      unsorted/fn_00759860.cpp
// Functions: 0x00759860 to 0x00759860, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_00757310_vector.h"

// FUNCTION: STARFLEETOP 0x00759860
tDir* std::vector<tDir>::erase( tDir* position )
{
	std::copy( position + 1, end(), position );
	for( tDir* last = _Last - 1; last != _Last; ++last )
		last->~tDir();
	--_Last;
	return position;
}
