// Unit:      Common/Stats/StatTracker.cpp
// Functions: 0x0070f440 to 0x0070f4a0, 4 in op/UNITS.tsv
// Evidence:  sdk-member (an SDK library object compiled from this file has these functions)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tStatTracker.h"

// FUNCTION: STARFLEETOP 0x0070f440
tStatTracker::tStatTracker()
	: field_04( false ), field_08( NULL )
{
}

// FUNCTION: STARFLEETOP 0x0070f460
// FUNCTION: STARFLEETOP 0x0070f480
tStatTracker::~tStatTracker()
{
	delete field_08;
}

extern "C" int atexit( void ( __cdecl * )() );
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x0070f590
void fn_0070f590()
{
	atexit( fn_004bd431 );
}
