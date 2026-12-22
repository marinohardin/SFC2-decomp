// Unit:      unsorted/tNetMsg_kRemoveItemFromStores.cpp
// Functions: 0x00441f43 to 0x00441f43, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetMsg_kRemoveItemFromStores.h"

extern char g_008408b8[];

// HYPOTHESIS: returns the address of the class's static map (0x008408b8).
// FUNCTION: STARFLEETOP 0x00441f43
const tNetMsg::tMapItem *tNetMsg_kRemoveItemFromStores::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_008408b8;
}
