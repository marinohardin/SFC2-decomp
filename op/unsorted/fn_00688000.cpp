// Unit:      unsorted/fn_00688000.cpp
// Functions: 0x00688240 to 0x00688630, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tScrollBox.h"

// FUNCTION: STARFLEETOP 0x006883a0
void tScrollRange::vfunction2( long param_1 )
{
	long old = m18;
	tMinMaxInt::vfunction2( param_1 );
	if ( old != m18 && m28 )
		m28->fn_006884a0();
}
