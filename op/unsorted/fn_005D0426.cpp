// Unit:      unsorted/fn_005D0426.cpp
// Functions: 0x005d0426 to 0x005d0426, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tRelay.h"

#include "unsorted/fn_005d0426_owner.h"




















extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005d041a
void fn_005d041a()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005d0426
fn_005d0426_owner::fn_005d0426_owner()
	: field_d0( new fn_005d0426_object )
{
}
