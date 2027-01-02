// Unit:      unsorted/fn_004F8000.cpp
// Functions: 0x004f8057 to 0x004f8057, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_HellboreBlast.h"
#include "unsorted/fn_0040ce21_type.h"

// FUNCTION: STARFLEETOP 0x004f8057
tFx_Base *fn_004f8057( float a, long id, tPoint3 position, float size )
{
	static fn_0040ce21_type marker( "See you in Hell" );
	return new tFx_HellboreBlast( a, id, position, size );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004f80da _$E2
