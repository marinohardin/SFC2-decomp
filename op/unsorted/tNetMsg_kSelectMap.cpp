// Unit:      unsorted/tNetMsg_kSelectMap.cpp
// Functions: 0x0045a3bb to 0x0045a3bb, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: no mapped fields; the map at 0x008436cc is returned with no run-time set-up.
struct tNetMsg_kSelectMap: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
};

// FUNCTION: STARFLEETOP 0x0045a3bb
const tNetMsg::tMapItem *tNetMsg_kSelectMap::mGetMap(void) const
{
	static tNetMsg::tMapItem map[] =
	{
		{	0, 0	}	// Terminator
	};
	return(map);
}
