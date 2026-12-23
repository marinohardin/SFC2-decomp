// Unit:      unsorted/tNetMsg_kSetPlayerTag.cpp
// Functions: 0x00459a18 to 0x00459a18, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetMsg_kSetPlayerTag.h"

// FUNCTION: STARFLEETOP 0x00459a18
const tNetMsg::tMapItem *tNetMsg_kSetPlayerTag::mGetMap(void) const
{
	static tNetMsg::tMapItem map[] =
	{
		MAKE_NMMI(tNetMsg_kSetPlayerTag, field_0x4),
		MAKE_NMMI(tNetMsg_kSetPlayerTag, field_0x8),
		{ 0, 0 }
	};
	return map;
}
