// Unit:      unsorted/fn_004454C1.cpp
// Functions: 0x004454c1 to 0x00445573, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: tShip.h declares the officers as raw storage for tOfficerList's copy constructor;
// this unit asks for the array, so that the compiler's vector constructor builds it.
#define SFCOP_OFFICER_ARRAY
#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tShip.h"
#include "unsorted/tShipSystemMask.h"
#include "unsorted/tStoresState.h"

// HYPOTHESIS: a global tMatrix at 0x0090b3b0; its name is not known.
// FUNCTION: STARFLEETOP 0x0044549e
// FUNCTION: STARFLEETOP 0x004454af
tMatrix g_0090b3b0;

// FUNCTION: STARFLEETOP 0x004454c1
tShipSystemMask::tShipSystemMask()
	: field_0xe4((c_00450e41 *) new tDamageState),
	  field_0xe8((tObject_00447415_limits *) new tStoresState),
	  field_0xec((tObject_0044715d_table *) new tOfficerList)
{
	field_0x4 = 0;
	field_0x5[0] = 0;
	field_0x88 = -1;
}

// FUNCTION: STARFLEETOP 0x00445573
tOfficerList::tOfficerList()
{
}
