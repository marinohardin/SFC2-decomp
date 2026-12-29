// Unit:      unsorted/tNetMsg_kGetItemAmountFromStores_00441F55.cpp
// Functions: 0x00441f55 to 0x00441f55, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetMsg_kGetItemAmountFromStores.h"

extern char g_008408e8[];

// HYPOTHESIS: returns the address of the class's static map (0x008408e8).
// FUNCTION: STARFLEETOP 0x00441f55
const tNetMsg::tMapItem *tNetMsg_kGetItemAmountFromStores::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_008408e8;
}
