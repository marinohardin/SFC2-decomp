// Unit:      unsorted/tNetMsg_kGetPercentAtMark_Trigger.cpp
// Functions: 0x00442ea3 to 0x00442ea3, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetMsg_kGetPercentAtMark_Trigger.h"

extern char g_00840a84[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x00442ea3
const tNetMsg::tMapItem *tNetMsg_kGetPercentAtMark_Trigger::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_00840a84;
}
