// Unit:      unsorted/tNetMsg_kSetPlayerBPVLimit.cpp
// Functions: 0x00459a24 to 0x00459a24, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tNetMsg_kSetPlayerBPVLimit.h"

extern char g_00843098[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x00459a24
const tNetMsg::tMapItem *tNetMsg_kSetPlayerBPVLimit::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_00843098;
}
