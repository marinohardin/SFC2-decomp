// Unit:      unsorted/tTeamSpec.cpp
// Functions: 0x00529b82 to 0x00529c13, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tTeamSpec.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// no code names the object or its class.
// FUNCTION: STARFLEETOP 0x00529b76
void fn_00529b76()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x00529b9e ??0tStrength@@QAE@ABV0@@Z

// MATCH-ONLY: never called; it makes the compiler emit tStrength's copy constructor here.
void fn_00529b9e_emit(const tStrength &other)
{
	tStrength copy(other);
}

// FUNCTION: STARFLEETOP 0x00529b82
// FUNCTION: STARFLEETOP 0x00529c13
tTeamSpec::~tTeamSpec()
{
}
