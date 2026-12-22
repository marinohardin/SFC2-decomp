// Unit:      unsorted/tNetMsg_kGetItemAmountFromStoresAtMark.cpp
// Functions: 0x00441f5b to 0x00441f5b, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetMsg_kGetItemAmountFromStoresAtMark.h"

extern char g_008408f8[];

// HYPOTHESIS: returns the address of the class's static map (0x008408f8).
// FUNCTION: STARFLEETOP 0x00441f5b
const tNetMsg::tMapItem *tNetMsg_kGetItemAmountFromStoresAtMark::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_008408f8;
}
