// Unit:      unsorted/tAIESGLanceOfficer.cpp
// Functions: 0x00511b57 to 0x00511b57, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tAIESGLanceOfficer.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: shared shutdown callback registered at startup; its original name is unknown.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00511b34
void fn_00511b34()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x00511b57
tAIESGLanceOfficer::tAIESGLanceOfficer(int aPowerParam, int aOfficerParam)
	: tAIWeaponOfficer(aPowerParam, aOfficerParam, 0x1f)
{
}
