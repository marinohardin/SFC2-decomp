// Unit:      unsorted/tTagInfo.cpp
// Functions: 0x0062dcd0 to 0x0062dcd0, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tTagInfo.h"

// MATCH-ONLY: never called; it makes VC6 emit the vftable and with it the deleting destructor
// claimed in the header; not a function of the original.
void fn_0062dcd0_use( tTagInfo* p )
{
	p->tTagInfo::~tTagInfo();
}
