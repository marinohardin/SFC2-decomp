// Unit:      unsorted/tButtonAsset.cpp
// Functions: 0x006793d0 to 0x00679740, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tButtonAsset_dtor.h"

// FUNCTION: STARFLEETOP 0x006793d0
tButtonAsset::tButtonAsset()
{
	field_114 = 0;
}

// MATCH-ONLY: never called; it makes VC6 emit 0x006794d0 and its deleting destructor, claimed on
// the inline definition in the header.
void fn_006794d0_emit( tButtonAsset* p )
{
	p->tButtonAsset::~tButtonAsset();
}
