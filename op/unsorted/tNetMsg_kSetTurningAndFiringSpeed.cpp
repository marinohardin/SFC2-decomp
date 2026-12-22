// Unit:      unsorted/tNetMsg_kSetTurningAndFiringSpeed.cpp
// Functions: 0x00459a06 to 0x00459a06, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetMsg_kSetTurningAndFiringSpeed.h"

extern char g_00843050[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x00459a06
const tNetMsg::tMapItem *tNetMsg_kSetTurningAndFiringSpeed::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_00843050;
}
