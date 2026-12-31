// Unit:      unsorted/fn_004AA865.cpp
// Functions: 0x004aa865 to 0x004aa875, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "Tiger/tstring.h"

// HYPOTHESIS: a global tMatrix at 0x009186f0; its name is not known.
// FUNCTION: STARFLEETOP 0x004aa838
// FUNCTION: STARFLEETOP 0x004aa849
tMatrix g_009186f0;

// HYPOTHESIS: a global tString at 0x009186c8; its name is not known.
// FUNCTION: STARFLEETOP 0x004aa881
// FUNCTION: STARFLEETOP 0x004aa875
// FUNCTION: STARFLEETOP 0x004aa865
tString g_009186c8 = "Assets/WeaponGroups/wqsb.ini";
