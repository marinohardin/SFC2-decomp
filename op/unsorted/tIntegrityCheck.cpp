// Unit:      unsorted/tIntegrityCheck.cpp
// Functions: 0x006ffbb0 to 0x006ffbd0, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Object.h"

// FUNCTION: STARFLEETOP 0x006ffbb0
// FUNCTION: STARFLEETOP 0x006ffbd0
tIntegrityCheck::~tIntegrityCheck()
{
	fObject->Integrity();
}
