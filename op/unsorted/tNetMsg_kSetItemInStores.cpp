// Unit:      unsorted/tNetMsg_kSetItemInStores.cpp
// Functions: 0x00441f4f to 0x00441f4f, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetMsg_kSetItemInStores.h"

extern char g_008408d8[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x00441f4f
const tNetMsg::tMapItem *tNetMsg_kSetItemInStores::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_008408d8;
}
