// Unit:      unsorted/tHETTacticalSubState.cpp
// Functions: 0x0049921b to 0x00499237, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#define tHETTacticalSubState_IMPLICIT_CONSTRUCTOR	// MATCH-ONLY: see the header
#include "unsorted/tHETTacticalSubState.h"

// MATCH-ONLY: a use of the class, so that the compiler emits its vtable and 0x0049921b.
tHETTacticalSubState* fn_0049921b_use()
{
	return new tHETTacticalSubState;
}

// MATCH-ONLY: the body is empty in the original; the work is the inlined base destructors.
// FUNCTION: STARFLEETOP 0x0049921b
// FUNCTION: STARFLEETOP 0x00499237
tHETTacticalSubState::~tHETTacticalSubState()
{
}
