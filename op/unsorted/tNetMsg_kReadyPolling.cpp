// Unit:      unsorted/tNetMsg_kReadyPolling.cpp
// Functions: 0x00459a3c to 0x00459a3c, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: one 4-byte field, from the map at 0x008430cc; its type and name are not known.
struct tNetMsg_kReadyPolling: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int field_0x4;
};

// FUNCTION: STARFLEETOP 0x00459a3c
const tNetMsg::tMapItem *tNetMsg_kReadyPolling::mGetMap(void) const
{
	static tNetMsg::tMapItem map[] =
	{
		MAKE_NMMI(tNetMsg_kReadyPolling, field_0x4),
		{ 0, 0 }
	};
	return map;
}
