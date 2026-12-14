// Unit:      unsorted/tControl.cpp
// Functions: 0x004c08f9 to 0x004c096f, 9 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tControl.h"

// FUNCTION: STARFLEETOP 0x004c096f
// FUNCTION: STARFLEETOP 0x004c0861
tControl::~tControl()
{
	fn_00686060();
}

// FUNCTION: STARFLEETOP 0x004c08f9
int tControl::vfunction20()
{
	return field_70;
}

// FUNCTION: STARFLEETOP 0x004c08fd
void tControl::vfunction21( int n )
{
	field_70 = n;
}
