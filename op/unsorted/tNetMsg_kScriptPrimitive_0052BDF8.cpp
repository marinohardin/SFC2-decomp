// Unit:      unsorted/tNetMsg_kScriptPrimitive_0052BDF8.cpp
// Functions: 0x0052bdf8 to 0x0052bdf8, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetMsg_kScriptPrimitive.h"

extern char g_0085993c[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x0052bdf8
const tNetMsg::tMapItem *tNetMsg_kScriptPrimitive::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_0085993c;
}
