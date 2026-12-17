// Unit:      unsorted/tNebula_Global.cpp
// Functions: 0x005088f7 to 0x00508a2f, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNebula_Global.h"


// HYPOTHESIS: the original defined the destructor inline and inlined it into the deleting
// destructor (0x005088f7); this unit does not emit the class's vtable, so here it is called.

// FUNCTION: STARFLEETOP 0x005088f7
// FUNCTION: STARFLEETOP 0x00508a2f
tNebula_Global::~tNebula_Global()
{
}
