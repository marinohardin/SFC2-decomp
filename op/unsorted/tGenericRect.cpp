// Unit:      unsorted/tGenericRect.cpp
// Functions: 0x004c3f1c to 0x004c3f38, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGenericRect.h"

// The implicit destructor.
// FUNCTION: STARFLEETOP 0x004c3f38 ??1tGenericRect@@UAE@XZ

// MATCH-ONLY: never called; constructing the class makes VC6 emit its vftable and with it the
// implicit destructor above.
tGenericRect* fn_new_generic_rect()
{
	return new tGenericRect;
}
