// Unit:      unsorted/fn_004F4CBE.cpp
// Functions: 0x004f4cbe to 0x004f4cbe, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0040ce21_type.h"

#include "unsorted/tFx_FusionCannon.h"

// HYPOTHESIS: the return type; the object built is a tFx_FusionCannon.
class fn_004f4cbe_object;




// FUNCTION: STARFLEETOP 0x004f4cbe
fn_004f4cbe_object *fn_004f4cbe( float value )
{
	static fn_0040ce21_type marker( "Cold Fusion!" );
	return (fn_004f4cbe_object *)new tFx_FusionCannon( value );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004f4d21 _$E2
