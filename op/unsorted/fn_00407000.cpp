// Unit:      unsorted/fn_00407000.cpp
// Functions: 0x004078c6 to 0x00407c12, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include "Tiger/tgfsys.h"

// HYPOTHESIS: a global std::string at 0x008931b0; its name is not known.
// FUNCTION: STARFLEETOP 0x00407933
// FUNCTION: STARFLEETOP 0x00407900
std::string g_008931b0 = "Race";

// HYPOTHESIS: a global std::string at 0x00893198; its name is not known.
// FUNCTION: STARFLEETOP 0x00407999
// FUNCTION: STARFLEETOP 0x00407966
std::string g_00893198 = "End";

// HYPOTHESIS: the session overrides the second virtual with an out-of-line copy, as it does the first.
// FUNCTION: STARFLEETOP 0x00407c12
void tSession::mInvalidate( void )
{
	fCookie = kInvalidCookie;
}
