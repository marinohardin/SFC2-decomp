// Unit:      unsorted/fn_00459A48.cpp
// Profile:   game-release (harness/units.json)

#include "unsorted/tApplication.h"

extern int g_00842c70;	// the ShowNetCommands setting; negative until it is read

// FUNCTION: STARFLEETOP 0x00459a48
void fn_00459a48()
{
	if (g_00842c70 < 0)
		g_00842c70 = g_p008cc580->vfunction5("Debug", "ShowNetCommands", 0) != 0;
}
