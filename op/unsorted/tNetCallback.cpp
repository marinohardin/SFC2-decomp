// Unit:      unsorted/tNetCallback.cpp
// Functions: 0x00430c52 to 0x00430c59, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetCallback.h"

// MATCH-ONLY: stands for a use not written; with inlining off the call makes the compiler emit
// the destructor, its vtable and its deleting destructor.
#pragma inline_depth(0)
void fn_00430c59_use( tNetCallback* object )
{
	object->tNetCallback::~tNetCallback();
}
#pragma inline_depth()
