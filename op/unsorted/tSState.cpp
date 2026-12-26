// Unit:      unsorted/tSState.cpp
// Functions: 0x004991a3 to 0x004991aa, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSState.h"

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the destructor on its own.
#pragma inline_depth( 0 )
void fn_004991a3_use( tSState *state )
{
	state->tSState::~tSState();
}
#pragma inline_depth()

// MATCH-ONLY: a use of the class, so that the compiler emits its vtable and deleting destructor.
tSState* fn_004991aa_use()
{
	return new tSState;
}
