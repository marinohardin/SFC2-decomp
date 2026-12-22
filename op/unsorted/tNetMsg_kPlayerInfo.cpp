// Unit:      unsorted/tNetMsg_kPlayerInfo.cpp
// Functions: 0x00433857 to 0x00433857, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tNetMsg_kPlayerInfo.h"

extern char g_0083ef58[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x00433857
const tNetMsg::tMapItem *tNetMsg_kPlayerInfo::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_0083ef58;
}
