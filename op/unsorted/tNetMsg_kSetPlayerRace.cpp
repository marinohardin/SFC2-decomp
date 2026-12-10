// Unit:      unsorted/tNetMsg_kSetPlayerRace.cpp
// Functions: 0x00459a1e to 0x00459a1e, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: five 4-byte fields, from the map at 0x00843080; their types and names are not known.
struct tNetMsg_kSetPlayerRace: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int field_0x4;
	int field_0x8;
	int field_0xc;
	int field_0x10;
	int field_0x14;
};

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
