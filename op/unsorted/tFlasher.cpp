// Unit:      unsorted/tFlasher.cpp
// Functions: 0x004c4513 to 0x004c451a, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFlasher.h"

// MATCH-ONLY: a use of the class, so that the compiler emits its vtable and deleting destructor.
tFlasher* fn_004c451a_use()
{
	return new tFlasher;
}

// MATCH-ONLY: a local beside a call, so that the unwind code takes the destructor out of line
// and the compiler emits 0x004c4513 here; the deleting destructor alone expands it.
void fn_004c4513_use()
{
	tFlasher flasher;
	fn_004c451a_use();
}
