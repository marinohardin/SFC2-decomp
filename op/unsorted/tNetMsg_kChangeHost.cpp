// Unit:      unsorted/tNetMsg_kChangeHost.cpp
// Functions: 0x00459a36 to 0x00459a36, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetMsg_kChangeHost.h"

// FUNCTION: STARFLEETOP 0x00459a36
const tNetMsg::tMapItem *tNetMsg_kChangeHost::mGetMap(void) const
{
	static tNetMsg::tMapItem map[] =
	{
		MAKE_NMMI(tNetMsg_kChangeHost, field_0x4),
		MAKE_NMMI(tNetMsg_kChangeHost, field_0x8),
		MAKE_NMMI(tNetMsg_kChangeHost, field_0xc),
		{	0, 0	}	// Terminator
	};
	return map;
}
