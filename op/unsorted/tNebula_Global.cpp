// Unit:      unsorted/tNebula_Global.cpp
// Functions: 0x005088f7 to 0x00508a2f, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNebula_Global.h"


// The deleting destructor (0x005088f7) is not claimed: the original inlines this destructor
// into it, while this out-of-class definition is called from it.
// HYPOTHESIS: the original defined the destructor inline; the unit that emitted the class's
// vtable is not known.

// FUNCTION: STARFLEETOP 0x00508a2f
tNebula_Global::~tNebula_Global()
{
}
