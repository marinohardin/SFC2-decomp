// Unit:      unsorted/tHETTacticalSubState_00499146.cpp
// Functions: 0x00499146 to 0x00499146, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tHETTacticalSubState.h"
// The class is in unsorted/tHETTacticalSubState.h, on its base tTacticalSubState (RTTI); empty
// lines keep the line numbers.





extern "C" int atexit( void (*func)(void) );
void fn_004bd431();

// HYPOTHESIS: arranges at exit the empty cleanup at 0x004bd431; the object it belongs to is not
// known.
// FUNCTION: STARFLEETOP 0x0049913a
void fn_0049913a()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x00499146
char *tHETTacticalSubState::vfunction4()
{
	return "HETCommand";
}
