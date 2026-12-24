// Unit:      unsorted/tVarImageBtn.cpp
// Functions: 0x004c98c6 to 0x004c9942, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tVarImageBtn.h"

// FUNCTION: STARFLEETOP 0x004c98c6
tVarImageBtn::tVarImageBtn()
{
	field_17c = true;
	vfunction18();
}

// FUNCTION: STARFLEETOP 0x004c9922
void tVarImageBtn::vfunction49( bool a )
{
	field_17c = a;
	if ( a )
		tControl::vfunction18();
	else
		vfunction50();
}
