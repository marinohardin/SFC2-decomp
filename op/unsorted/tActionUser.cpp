// Unit:      unsorted/tActionUser.cpp
// Functions: 0x004c7d96 to 0x004c7d96, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tActionUser.h"

// FUNCTION: STARFLEETOP 0x004c7d96 ??_GtActionUser@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x004c7db2 ??1tActionUser@@UAE@XZ

// MATCH-ONLY: never called; a constructed object makes the compiler emit the class's vftable and
// with it the deleting destructor (0x004c7d96) and the implicit destructor (0x004c7db2).
tActionUser *fn_004c7d96_emit()
{
	return new tActionUser;
}
