// Unit:      unsorted/tNetMsg_kAddItemToStores.cpp
// Functions: 0x00441f49 to 0x00441f49, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetMsg_kAddItemToStores.h"

extern char g_008408c8[];

// HYPOTHESIS: returns the address of the class's static map (0x008408c8).
// FUNCTION: STARFLEETOP 0x00441f49
const tNetMsg::tMapItem *tNetMsg_kAddItemToStores::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_008408c8;
}
