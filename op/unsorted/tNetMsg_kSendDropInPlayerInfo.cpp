// Unit:      unsorted/tNetMsg_kSendDropInPlayerInfo.cpp
// Functions: 0x00459a42 to 0x00459a42, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Source/network/NetMsgClass.h"

#include "unsorted/tNetMsg_kSendDropInPlayerInfo.h"





// FUNCTION: STARFLEETOP 0x00459a42
const tNetMsg::tMapItem *tNetMsg_kSendDropInPlayerInfo::mGetMap(void) const
{
	static tNetMsg::tMapItem map[] =
	{
		{ 0, 0 }
	};
	return map;
}
