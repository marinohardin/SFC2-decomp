// Unit:      unsorted/tNetMsg_Header.cpp
// Functions: 0x00431ea9 to 0x00431ee0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Source/network/tNetMsg_Header.h"

// HYPOTHESIS: the map's entries (the table at 0x0083edd8) are the three fields in order.
// FUNCTION: STARFLEETOP 0x00431eda
const tNetMsg::tMapItem *tNetMsg_Header::mGetMap(void) const
{
	static tNetMsg::tMapItem map[] =
	{
		MAKE_NMMI(tNetMsg_Header, field_8),
		MAKE_NMMI(tNetMsg_Header, field_10),
		MAKE_NMMI(tNetMsg_Header, field_14),
		{	0, 0	}	// Terminator
	};
	return(map);
}
