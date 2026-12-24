// Unit:      unsorted/fn_004F4CBE.cpp
// Functions: 0x004f4cbe to 0x004f4cbe, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0040ce21_type.h"

// HYPOTHESIS: 0x44 bytes, built out of line by 0x004f46b4 (tFx_FusionCannon) from a float.
class fn_004f4cbe_object
{
public:
	fn_004f4cbe_object( float value );

	char field_00[ 0x44 ];
};

// FUNCTION: STARFLEETOP 0x004f4cbe
fn_004f4cbe_object *fn_004f4cbe( float value )
{
	static fn_0040ce21_type marker( "Cold Fusion!" );
	return new fn_004f4cbe_object( value );
}
