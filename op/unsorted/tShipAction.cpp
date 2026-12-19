// Unit:      unsorted/tShipAction.cpp
// Functions: 0x005241b2 to 0x005241b2, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "tShipCommand.h"

// FUNCTION: STARFLEETOP 0x005241b2
tShipAction::tShipAction(int param_1, int param_2)
	: tShipCommand(param_1, param_2)
{
	field_c = 1;
}
