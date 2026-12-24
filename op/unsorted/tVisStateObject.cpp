// Unit:      unsorted/tVisStateObject.cpp
// Functions: 0x004c0850 to 0x004c08bf, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tControl.h"

// The implicit destructor.
// FUNCTION: STARFLEETOP 0x004c08bf ??1tVisStateObject@@UAE@XZ

// MATCH-ONLY: never called; constructing an array hands the destructor's address to the vector
// iterator, which makes VC6 emit the implicit destructor above.
tVisStateObject* fn_new_vis_state_objects()
{
	return new tVisStateObject[2];
}
