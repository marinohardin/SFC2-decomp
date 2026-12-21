// Unit:      unsorted/fn_00508000.cpp
// Functions: 0x00508076 to 0x00508076, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tObject_0040ce21.h"

// HYPOTHESIS: the 0x9a8-byte tFx_Transporter (unsorted/tFx_Transporter.h declares no constructor);
// its constructor (0x0050790b) takes a float, which it stores at +0x980.
class fn_00508076_object
{
public:
	fn_00508076_object( float value );
	char field_00[0x9a8];
};

// HYPOTHESIS: a factory that builds the effect and, once, a report object.
// FUNCTION: STARFLEETOP 0x00508076
fn_00508076_object *fn_00508076( float value )
{
	static tObject_0040ce21 report( "One to beam up Mister Scott" );
	return new fn_00508076_object( value );
}
