// Unit:      unsorted/fn_00508000.cpp
// Functions: 0x00508076 to 0x00508076, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Transporter.h"
#include "unsorted/tObject_0040ce21.h"

// HYPOTHESIS: a factory that builds the effect and, once, a report object.
// FUNCTION: STARFLEETOP 0x00508076
tFx_Transporter *fn_00508076( float value )
{
	static tObject_0040ce21 report( "One to beam up Mister Scott" );
	return new tFx_Transporter( value );
}

// The exit destructor of `report`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x005080dc _$E2
