// Unit:      unsorted/tNetMsg_kTransportMen_004197E3.cpp
// Functions: 0x004197e3 to 0x004197e3, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tNetMsg_kTransportMen.h"

extern char g_0083d128[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x004197e3
const tNetMsg::tMapItem *tNetMsg_kTransportMen::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_0083d128;
}
