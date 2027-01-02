// Unit:      unsorted/fn_004FE786.cpp
// Functions: 0x004fe786 to 0x004fe786, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_MineBlast.h"
#include "unsorted/tObject_0040ce21.h"

// HYPOTHESIS: makes the effect from a float, taken to be its size, and builds a report object once.
// FUNCTION: STARFLEETOP 0x004fe786
tFx_MineBlast *fn_004fe786( float aValue )
{
	static tObject_0040ce21 report( "Oh my, what will we do" );
	return new tFx_MineBlast( aValue );
}

// The exit destructor of `report`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004fe7e9 _$E2
