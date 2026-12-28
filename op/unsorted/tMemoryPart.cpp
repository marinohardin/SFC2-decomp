// Unit:      unsorted/tMemoryPart.cpp
// Functions: 0x00435043 to 0x0043504e, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMemoryPart.h"

// MATCH-ONLY: the original's destructor body is empty; the destructor and the deleting destructor are exact with it.
// Inline, as twMemoryPart's destructor expands it (unsorted/tMemoryPart.h).
// FUNCTION: STARFLEETOP 0x0043504e
// FUNCTION: STARFLEETOP 0x00435043
inline tMemoryPart::~tMemoryPart( void )
{
}

// MATCH-ONLY: never called; the call makes the compiler emit the destructor, and with the vftable the
// destructor stores the deleting destructor.
#pragma inline_depth( 0 )
void fn_00435043_emit( tMemoryPart *part )
{
	part->tMemoryPart::~tMemoryPart();
}
#pragma inline_depth()
