// Unit:      unsorted/tNetMsg_kClearPreviousTrigger.cpp
// Functions: 0x00442ea9 to 0x00442ea9, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tNetMsg_kClearPreviousTrigger.h"

extern char g_00840a94[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x00442ea9
const tNetMsg::tMapItem *tNetMsg_kClearPreviousTrigger::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_00840a94;
}
