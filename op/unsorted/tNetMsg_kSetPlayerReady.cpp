// Unit:      unsorted/tNetMsg_kSetPlayerReady.cpp
// Functions: 0x00459a0c to 0x00459a0c, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetMsg_kSetPlayerReady.h"

// FUNCTION: STARFLEETOP 0x00459a0c
const tNetMsg::tMapItem *tNetMsg_kSetPlayerReady::mGetMap(void) const
{
	static tNetMsg::tMapItem map[] =
	{
		MAKE_NMMI(tNetMsg_kSetPlayerReady, fField4),
		MAKE_NMMI(tNetMsg_kSetPlayerReady, fField8),
		{	0, 0	}	// Terminator
	};
	return map;
}
