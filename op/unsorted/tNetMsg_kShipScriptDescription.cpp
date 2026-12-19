// Unit:      unsorted/tNetMsg_kShipScriptDescription.cpp
// Functions: 0x0045c282 to 0x0045c282, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetMsg_kShipScriptDescription.h"

extern char g_00843890[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x0045c282
const tNetMsg::tMapItem *tNetMsg_kShipScriptDescription::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_00843890;
}
