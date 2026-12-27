// Unit:      unsorted/tNetMsg_kSetGameSpeed.cpp
// Functions: 0x00459a00 to 0x00459a00, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetMsg_kSetGameSpeed.h"

extern int g_00843048[];

// HYPOTHESIS: returns the address of the class's static map.
// FUNCTION: STARFLEETOP 0x00459a00
const tNetMsg::tMapItem *tNetMsg_kSetGameSpeed::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_00843048;
}
