// Unit:      unsorted/tNebula_GlobalExt.cpp
// Functions: 0x00508a36 to 0x00509077, 9 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNebula_GlobalExt.h"
#include "unsorted/tShipSystemMask.h"

// HYPOTHESIS: the six preset colours, three floats each.
extern float g_00967ab8[6][3];

// FUNCTION: STARFLEETOP 0x00508f5a
void tNebula_GlobalExt::fn_00508f5a( unsigned char on )
{
	field_04 = on != 0;
}

// The linker folds this body with tNebula_GlobalExt slot 3 and tHelpMgr_SFC slot 10 (each reads
// the byte at +4); the exe's callers name tShipSystemMask's copy.
// FUNCTION: STARFLEETOP 0x00508f68
char tShipSystemMask::fn_00508f68()
{
	return field_0x4;
}

// FUNCTION: STARFLEETOP 0x00508f6c
void tNebula_GlobalExt::fn_00508f6c( int preset )
{
	if (preset > 5 || preset < 0) {
		preset = 0;
	}
	fn_00508fa7( g_00967ab8[preset][0], g_00967ab8[preset][1], g_00967ab8[preset][2] );
}

// FUNCTION: STARFLEETOP 0x00509057
void tNebula_GlobalExt::fn_00509057( const float *colour )
{
	fn_00508fa7( colour[0], colour[1], colour[2] );
}

// FUNCTION: STARFLEETOP 0x00509077
void tNebula_GlobalExt::fn_00509077( float *colour )
{
	colour[0] = field_10;
	colour[1] = field_14;
	colour[2] = field_18;
}
