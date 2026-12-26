// Unit:      unsorted/tNetMsg_kSetPlayerTeam.cpp
// Functions: 0x00459a12 to 0x00459a12, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetMsg_kSetPlayerTeam.h"

// FUNCTION: STARFLEETOP 0x00459a12
const tNetMsg::tMapItem *tNetMsg_kSetPlayerTeam::mGetMap(void) const
{
	static tNetMsg::tMapItem map[] =
	{
		MAKE_NMMI(tNetMsg_kSetPlayerTeam, field_0x4),
		MAKE_NMMI(tNetMsg_kSetPlayerTeam, field_0x8),
		{	0, 0	}	// Terminator
	};
	return map;
}
