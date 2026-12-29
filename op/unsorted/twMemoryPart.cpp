// Unit:      unsorted/twMemoryPart.cpp
// Functions: 0x00434fe0 to 0x00434ffc, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: see unsorted/tMemoryPart.h and Tiger/twMemoryPart.h.
#define TMEMORYPART_INLINE_DESTRUCTOR
#define TWMEMORYPART_DESTRUCTOR
#include "Tiger/twMemoryPart.h"

// MATCH-ONLY: the original's destructor body is empty; an implicit destructor does not store
// the class's vftable as the original does.
// FUNCTION: STARFLEETOP 0x00434fe0
// FUNCTION: STARFLEETOP 0x00434ffc
twMemoryPart::~twMemoryPart( void )
{
}
