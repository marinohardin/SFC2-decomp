// Unit:      unsorted/tNetMsg_kClearPreviousStoresTrigger.cpp
// Functions: 0x00441f61 to 0x00441f61, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetMsg_kClearPreviousStoresTrigger.h"

extern char g_00840908[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x00441f61
const tNetMsg::tMapItem *tNetMsg_kClearPreviousStoresTrigger::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_00840908;
}
