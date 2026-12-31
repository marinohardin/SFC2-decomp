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

extern "C" int atexit( void ( __cdecl * )() );
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x006ffc00
void fn_006ffc00()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: registers the same empty destructor for another global not identified.
// FUNCTION: STARFLEETOP 0x006ffc30
void fn_006ffc30()
{
	atexit( fn_004bd431 );
}
