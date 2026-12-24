// Unit:      unsorted/tBltPart.cpp
// Functions: 0x006738e0 to 0x00673920, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tTigerQ3BltPart.h"

// MATCH-ONLY: never called; it makes VC6 emit 0x00673910 out of line and its deleting destructor,
// claimed on the inline definition in the header.
#pragma inline_depth(0)
void fn_00673910_emit( tBltPart* p )
{
	p->tBltPart::~tBltPart();
}
#pragma inline_depth()
