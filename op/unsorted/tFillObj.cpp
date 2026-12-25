// Unit:      unsorted/tFillObj.cpp
// Functions: 0x00694070 to 0x00694070, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tFillObj.h"
#include "unsorted/tSurface.h"

// FUNCTION: STARFLEETOP 0x00694070
void tFillObj::fn_00694070( const tRect *area )
{
	if ( field_14 && ( field_40 & 1 ) )
		field_14->fn_00675470( (int)m60, area, 0, 1, 0 );
}
