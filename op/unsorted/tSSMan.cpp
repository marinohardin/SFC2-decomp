// Unit:      unsorted/tSSMan.cpp
// Functions: 0x004bc952 to 0x004bc959, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSSMan.h"

// The deleting destructor (0x004bc959) is claimed on the inline destructor in unsorted/tSSMan.h.
// MATCH-ONLY: a use of the destructor, so that the compiler emits the vftable and the deleting
// destructor. Not a function of the original.
void fn_004bc959_use( tSSMan *man )
{
	man->tSSMan::~tSSMan();
}
