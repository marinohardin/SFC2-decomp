// Unit:      unsorted/taiTRBeamOfficer_00513CB0.cpp
// Functions: 0x00513cb0 to 0x00513cb0, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/taiTRBeamOfficer.h"

// FUNCTION: STARFLEETOP 0x00513cb0
taiTRBeamOfficer::taiTRBeamOfficer( int aPowerParam, int aOfficerParam ) :
	tAIWeaponOfficer( aPowerParam, aOfficerParam, 0x21, 0x22 )
{
}
