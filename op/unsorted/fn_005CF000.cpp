// Unit:      unsorted/fn_005CF000.cpp
// Functions: 0x005cf073 to 0x005cf073, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: the owner is unknown; the member answers its own address.
#include "unsorted/fn_005cf073_owner.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005cf067
void fn_005cf067()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005cf073
fn_005cf073_owner *fn_005cf073_owner::fn_005cf073()
{
	return this;
}
