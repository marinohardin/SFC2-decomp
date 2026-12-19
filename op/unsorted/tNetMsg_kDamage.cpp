// Unit:      unsorted/tNetMsg_kDamage.cpp
// Functions: 0x004109c9 to 0x004109c9, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Source/entity/tNetMsg_kDamage.h"

extern char g_0083bf88[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x004109c9
const tNetMsg::tMapItem *tNetMsg_kDamage::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_0083bf88;
}
