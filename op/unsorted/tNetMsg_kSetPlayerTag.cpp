// Unit:      unsorted/tNetMsg_kSetPlayerTag.cpp
// Functions: 0x00459a18 to 0x00459a18, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: two 4-byte fields, from the map at 0x00843074; their names are not known.
struct tNetMsg_kSetPlayerTag: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int field_0x4;
	int field_0x8;
};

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
