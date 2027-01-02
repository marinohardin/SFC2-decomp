// Unit:      unsorted/fn_004EECAD.cpp
// Functions: 0x004eecad to 0x004eecad, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0040ce21_type.h"

// HYPOTHESIS: 0x3c bytes, built out of line by 0x004ee98c (tFx_DisruptorMuzzleFlash's
// constructor) from a float, though that class's header declares a tBmpSurf* argument.
class fn_004eecad_object
{
public:
	fn_004eecad_object( float value );

	char field_00[ 0x3c ];
};

// FUNCTION: STARFLEETOP 0x004eecad
fn_004eecad_object *fn_004eecad( float value )
{
	static fn_0040ce21_type marker( "'Go straight to Hell', Excuse me!" );
	return new fn_004eecad_object( value );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004eed10 _$E2
