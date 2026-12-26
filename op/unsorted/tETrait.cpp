// Unit:      unsorted/tETrait.cpp
// Functions: 0x00520a35 to 0x00520a3c, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tETrait.h"

// MATCH-ONLY: never called; the inlined destructor stores the class's vftable, which makes the
// unit emit the vftable and with it the deleting destructor.
void fn_00520a3c_use(tETrait *p)
{
	p->tETrait::~tETrait();
}

// FUNCTION: STARFLEETOP 0x00520a3c ??_GtETrait@@UAEPAXI@Z
