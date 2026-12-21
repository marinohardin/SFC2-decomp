// Unit:      unsorted/tCommandDisengage.cpp
// Functions: 0x005243bf to 0x005243e0, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShipCommand.h"

// FUNCTION: STARFLEETOP 0x005243bf
tCommandDisengage::tCommandDisengage(int param_1, int param_2)
	: tShipCommand(0xb, param_2)
{
	field_10 = param_1;
}

// FUNCTION: STARFLEETOP 0x005243e0
int tCommandDisengage::vfunction1()
{
	return (int)new tCommandDisengage(*this);
}
