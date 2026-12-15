// Placeholder written by tools/units.py. Delete this block when the unit's first
// function lands; the generator never touches a file with content.
// Unit:      unsorted/fn_004454C1.cpp
// Functions: 0x004454c1 to 0x00445573, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShip.h"

#include <new>

// HYPOTHESIS: the original declares the member as seven tOfficer and builds them with the
// compiler's vector constructor; with the raw storage in tShip.h (needed by the copy
// constructor at 0x00427fb2) the officers are built in a loop here instead.
// FUNCTION: STARFLEETOP 0x00445573
tOfficerList::tOfficerList()
{
	for ( int i = 0; i < 7; i++ )
		new ( &field_0xc[i * 0x28] ) tOfficer();
}
