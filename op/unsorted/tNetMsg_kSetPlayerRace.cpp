// Unit:      unsorted/tNetMsg_kSetPlayerRace.cpp
// Functions: 0x00459a1e to 0x00459a1e, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Source/network/NetMsgClass.h"

#include "unsorted/tNetMsg_kSetPlayerRace.h"
// The class is in unsorted/tNetMsg_kSetPlayerRace.h; empty lines keep the line numbers.









// FUNCTION: STARFLEETOP 0x00459a1e
const tNetMsg::tMapItem *tNetMsg_kSetPlayerRace::mGetMap(void) const
{
	static tNetMsg::tMapItem map[] =
	{
		MAKE_NMMI(tNetMsg_kSetPlayerRace, field_0x4),
		MAKE_NMMI(tNetMsg_kSetPlayerRace, field_0x8),
		MAKE_NMMI(tNetMsg_kSetPlayerRace, field_0xc),
		MAKE_NMMI(tNetMsg_kSetPlayerRace, field_0x10),
		MAKE_NMMI(tNetMsg_kSetPlayerRace, field_0x14),
		{ 0, 0 }
	};
	return map;
}
