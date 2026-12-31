// Unit:      unsorted/taiTRBeamOfficer_00513CB0.cpp
// Functions: 0x00513cb0 to 0x00513cb0, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/taiTRBeamOfficer.h"

#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096d9c0; its name is not known.
// FUNCTION: STARFLEETOP 0x00513c8d
// FUNCTION: STARFLEETOP 0x00513c9e
g_0096d858_Owner g_0096d9c0;

// FUNCTION: STARFLEETOP 0x00513cb0
taiTRBeamOfficer::taiTRBeamOfficer( int aPowerParam, int aOfficerParam ) :
	tAIWeaponOfficer( aPowerParam, aOfficerParam, 0x21, 0x22 )
{
}
