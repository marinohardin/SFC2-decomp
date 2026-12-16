// Unit:      unsorted/tSFCStatic.cpp
// Functions: 0x004cc162 to 0x004cc59e, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSFCStatic.h"

// FUNCTION: STARFLEETOP 0x004cc162
// FUNCTION: STARFLEETOP 0x004cc17e
tSFCStatic::~tSFCStatic()
{
	if ( field_a0 )
		operator delete( field_a0 );
	if ( field_b0 )
	{
		field_b0->vfunction12();
		field_b0 = 0;
	}
}
