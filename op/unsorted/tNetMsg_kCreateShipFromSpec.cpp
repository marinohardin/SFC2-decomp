// Unit:      unsorted/tNetMsg_kCreateShipFromSpec.cpp
// Functions: 0x0044f8fa to 0x0044f936, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetMsg_kCreateShipFromSpec.h"

// FUNCTION: STARFLEETOP 0x0044f8fa
inline tNetMsg_kCreateShipFromSpec::~tNetMsg_kCreateShipFromSpec()
{
}

// MATCH-ONLY: never called; makes VC6 emit the inline destructor above.
#pragma inline_depth( 0 )
void fn_emit_0044f8fa( tNetMsg_kCreateShipFromSpec* message )
{
	message->~tNetMsg_kCreateShipFromSpec();
}
#pragma inline_depth()

extern char g_00841b48[];

// HYPOTHESIS: returns the address of the class's static map (0x00841b48).
// FUNCTION: STARFLEETOP 0x0044f936
const tNetMsg::tMapItem *tNetMsg_kCreateShipFromSpec::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_00841b48;
}
