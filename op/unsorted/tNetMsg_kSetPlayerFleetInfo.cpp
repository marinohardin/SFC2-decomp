// Unit:      unsorted/tNetMsg_kSetPlayerFleetInfo.cpp
// Functions: 0x00459a2a to 0x00459a2a, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetMsg_kSetPlayerFleetInfo.h"

extern char g_008430a4[];

// HYPOTHESIS: returns the address of the class's static map (0x008430a4).
// FUNCTION: STARFLEETOP 0x00459a2a
const tNetMsg::tMapItem *tNetMsg_kSetPlayerFleetInfo::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_008430a4;
}
