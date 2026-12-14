// Unit:      unsorted/tESG2.cpp
// Functions: 0x004dc7e3 to 0x004dccce, 13 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tESG2.h"
#include "unsorted/tShipSystems.h"

// HYPOTHESIS: the object at field_2c is the ship's tShipSystems: the slots used through it
// match that class's virtuals, and the slot at offset 0x200 takes a float there.
// FUNCTION: STARFLEETOP 0x004dc8b4
void tESG2::vfunction80()
{
	tBaseWeapon::vfunction80();
	((tShipSystems *)field_2c)->vfunction129(field_38);
}
