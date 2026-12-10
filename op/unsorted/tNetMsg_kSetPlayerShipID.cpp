// Unit:      unsorted/tNetMsg_kSetPlayerShipID.cpp
// Functions: 0x004598ce to 0x004598ce, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: two 4-byte fields, from the map at 0x0084303c; their names are not known.
struct tNetMsg_kSetPlayerShipID: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int field_0x4;
	int field_0x8;
};

// FUNCTION: STARFLEETOP 0x004598ce
const tNetMsg::tMapItem *tNetMsg_kSetPlayerShipID::mGetMap(void) const
{
	static tNetMsg::tMapItem map[] =
	{
		MAKE_NMMI(tNetMsg_kSetPlayerShipID, field_0x4),
		MAKE_NMMI(tNetMsg_kSetPlayerShipID, field_0x8),
		{ 0, 0 }
	};
	return map;
}
