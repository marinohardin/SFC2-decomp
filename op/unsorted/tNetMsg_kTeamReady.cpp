// Unit:      unsorted/tNetMsg_kTeamReady.cpp
// Functions: 0x0045c23c to 0x0045c23c, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetMsg_kTeamReady.h"

extern char g_00843854[];

// FUNCTION: STARFLEETOP 0x0045c23c
const tNetMsg::tMapItem *tNetMsg_kTeamReady::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_00843854;
}
