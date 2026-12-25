// Unit:      unsorted/fn_004454C1.cpp
// Functions: 0x004454c1 to 0x00445573, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: tShip.h declares the officers as raw storage for tOfficerList's copy constructor;
// this unit asks for the array, so that the compiler's vector constructor builds it.
#define SFCOP_OFFICER_ARRAY
#include "unsorted/tShip.h"

// FUNCTION: STARFLEETOP 0x00445573
tOfficerList::tOfficerList()
{
}
